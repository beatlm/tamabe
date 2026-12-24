#include <Arduino_GFX_Library.h>
#include "menu.h"
#include "animations.h"
#include "behavior.h"
#include "config.h"
#include "display.h"
#include "games.h"
#include "pixel_art.h"
#include "sound.h"
#include "storage.h"

enum class View : uint8_t { Home, Menu, Message, Game };
constexpr unsigned long MENU_TIMEOUT_MS = 20000, MESSAGE_MIN_MS = 600;
enum class Option : uint8_t { Feed, Play, Sleep, Clean, Apples, Coins };
struct OptionDef {
  Option id;
  const char* name;
  const char* const* icon;
};
static const OptionDef OPTIONS[] = {
    {Option::Feed, "Alimentar", ART_APPLE}, {Option::Play, "Jugar", ART_BALL},
    {Option::Sleep, "Dormir", ART_MOON},    {Option::Clean, "Limpiar", ART_BROOM},
    {Option::Apples, "Manzanas", ART_TREE}, {Option::Coins, "Carrera", ART_COIN},
};
constexpr int OPTION_COUNT = sizeof(OPTIONS) / sizeof(OPTIONS[0]);

static View view = View::Home;
static GameId game = GameId::Apples;
static int selected = 0;
static unsigned long viewSince = 0;

static const uint16_t C_WHITE = RGB565(255, 255, 255), C_INK = RGB565(25, 18, 33), C_PINK = RGB565(222, 56, 128),
                      C_GRAY = RGB565(120, 120, 130);

static void centered(const char* text, int y, int size, uint16_t color) {
  Arduino_GFX* g = overlay();
  g->setTextSize(size);
  g->setTextColor(color);
  g->setCursor((SCREEN_W - (int)strlen(text) * 6 * size) / 2, y);
  g->print(text);
}

static void show(View v, unsigned long now) {
  view = v;
  viewSince = now;
}

static void goHome(const Pet& p) {
  view = View::Home;
  updateBehavior(p);  // Para volver ya con la cara que toca
  drawHome(p);
}

static void drawMenu(const Pet& p) {
  Arduino_GFX* g = overlay();
  g->fillScreen(C_WHITE);
  g->setTextSize(2);
  g->setTextColor(C_INK);
  g->setCursor(20, 10);
  g->print("MENU");
  char text[12];
  snprintf(text, sizeof(text), "%u", (unsigned)p.monedas);
  const int coinsX = 220 - (int)strlen(text) * 12;
  g->setCursor(coinsX, 10);
  g->print(text);
  drawArt(ART_COIN, coinsX - 22, 9);
  for (int i = 0; i < OPTION_COUNT; i++) {
    const int y = 34 + i * 30;
    const bool wakes = OPTIONS[i].id == Option::Sleep && p.durmiendo;
    if (i == selected) {
      g->fillRect(14, y, 212, 28, C_PINK);
      g->fillRect(18, y + 3, 22, 22, C_WHITE);
    }
    drawArt(wakes ? ART_SUN : OPTIONS[i].icon, 21, y + 6);
    g->setTextColor(i == selected ? C_WHITE : C_INK);
    g->setCursor(52, y + 7);
    g->print(wakes ? "Despertar" : OPTIONS[i].name);
  }
  centered("BOOT siguiente  PWR elegir  PLUS salir", 224, 1, C_GRAY);
  flushOverlay();
}

static void showMessage(const char* title, const char* line1, const char* line2, unsigned long now) {
  overlay()->fillScreen(C_WHITE);
  centered(title, 60, 3, C_PINK);
  centered(line1, 110, 2, C_INK);
  centered(line2, 140, 2, C_INK);
  centered("Pulsa un boton", 220, 1, C_GRAY);
  flushOverlay();
  show(View::Message, now);
}

static void refuse(const char* reason, unsigned long now) {
  playSound(SoundId::Refuse);
  showMessage("AHORA NO", reason, "", now);
}

static void feed(Pet& p) {
  alimentar(p);
  playAnimation(AnimationId::Eat);
  playSound(SoundId::Eat);
  Serial.println("Accion: alimentar");
}

static void play(Pet& p) {
  const bool wasFull = p.felicidad == 100;
  if (!jugar(p)) {
    playAnimation(AnimationId::Angry);
    playSound(SoundId::Refuse);
    Serial.println("Sin energia: no quiere jugar");
    return;
  }
  const bool love = !wasFull && p.felicidad == 100;
  playAnimation(love ? AnimationId::Love : AnimationId::Jump);
  playSound(love ? SoundId::Love : SoundId::Play);
  Serial.println("Accion: jugar");
}

static void toggleSleep(Pet& p) {
  const bool was = p.durmiendo;
  alternarSueno(p);
  if (was)
    playAnimation(AnimationId::WakeUp);
  playSound(was ? SoundId::WakeUp : SoundId::Sleep);
  Serial.println(was ? "Accion: despertar" : "Accion: dormir");
}

static void clean(Pet& p) {
  savePet(p);
  playSound(SoundId::Clean);
  if (!p.durmiendo)
    playAnimation(AnimationId::Love);
  Serial.println("Accion: limpiar");
}

static void choose(Pet& p, unsigned long now) {
  const Option option = OPTIONS[selected].id;
  // Dormida solo se puede despertar o limpiar.
  if (p.durmiendo && option != Option::Sleep && option != Option::Clean) {
    refuse("Esta dormida", now);
    return;
  }
  switch (option) {
    case Option::Feed: feed(p); break;
    case Option::Play: play(p); break;
    case Option::Sleep: toggleSleep(p); break;
    case Option::Clean:
      if (!limpiar(p)) {
        playSound(SoundId::Menu);
        showMessage("LIMPIAR", "Ya esta limpia", "", now);
        return;
      }
      clean(p);
      break;
    case Option::Apples:
    case Option::Coins:
      if (!empezarMinijuego(p)) {
        refuse("Esta cansada", now);
        return;
      }
      game = option == Option::Apples ? GameId::Apples : GameId::Coins;
      startGame(game, now);
      show(View::Game, now);
      return;
  }
  goHome(p);
}

static void finishGame(Pet& p, unsigned long now) {
  const int score = gameScore(), before = p.felicidad;
  premiarMinijuego(p, score, game == GameId::Coins ? score : 0);
  savePet(p);
  playSound(score > 0 ? SoundId::Love : SoundId::Refuse);
  char line1[24], line2[24];
  snprintf(line1, sizeof(line1), game == GameId::Coins ? "Monedas: +%d" : "Manzanas: %d", score);
  snprintf(line2, sizeof(line2), "Felicidad: +%d", p.felicidad - before);
  Serial.println(line1);
  showMessage("FIN", line1, line2, now);
}

bool updateMenu(Pet& p, const Buttons& b, unsigned long now) {
  const bool anyPressed = b.bootPressed || b.plusPressed || b.pwrPressed;
  switch (view) {
    case View::Home:
      if (!b.bootPressed)
        return false;
      if (!beginOverlay()) {
        Serial.println("ERROR: sin memoria para el menu");
        return false;
      }
      selected = 0;
      playSound(SoundId::Menu);
      show(View::Menu, now);
      drawMenu(p);
      break;
    case View::Menu:
      if (b.plusPressed || now - viewSince >= MENU_TIMEOUT_MS) {
        goHome(p);
      } else if (b.pwrPressed) {
        choose(p, now);
      } else if (b.bootPressed) {
        selected = (selected + 1) % OPTION_COUNT;
        playSound(SoundId::Menu);
        show(View::Menu, now);
        drawMenu(p);
      }
      break;
    case View::Message:
      if ((anyPressed && now - viewSince >= MESSAGE_MIN_MS) || now - viewSince >= MENU_TIMEOUT_MS)
        goHome(p);
      break;
    case View::Game:
      if (updateGame(b, lifeStage(p), now))
        finishGame(p, now);
      break;
  }
  return true;
}
