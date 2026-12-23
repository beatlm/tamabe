#include <Arduino_GFX_Library.h>
#include "menu.h"
#include "animations.h"
#include "config.h"
#include "display.h"
#include "games.h"
#include "sound.h"
#include "storage.h"

enum class View : uint8_t { Home, Menu, Message, Game };
constexpr unsigned long MENU_TIMEOUT_MS = 20000, MESSAGE_MIN_MS = 600;
constexpr int OPTION_COUNT = 3;
static const char* const OPTIONS[OPTION_COUNT] = {"Limpiar", "Manzanas", "Carrera"};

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
  ignorePlusUntilRelease();
  drawHome(p);
}

static void drawMenu(const Pet& p) {
  Arduino_GFX* g = overlay();
  g->fillScreen(C_WHITE);
  centered("MENU", 12, 3, C_INK);
  for (int i = 0; i < OPTION_COUNT; i++) {
    const int y = 48 + i * 42;
    if (i == selected)
      g->fillRect(20, y, 200, 36, C_PINK);
    centered(OPTIONS[i], y + 10, 2, i == selected ? C_WHITE : C_INK);
  }
  char text[24];
  snprintf(text, sizeof(text), "Monedas: %u", (unsigned)p.monedas);
  centered(text, 182, 2, C_INK);
  centered("PLUS siguiente  BOOT elegir  PWR salir", 220, 1, C_GRAY);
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

static void choose(Pet& p, unsigned long now) {
  if (selected == 0) {
    if (!limpiar(p)) {
      playSound(SoundId::Menu);
      showMessage("LIMPIAR", "Ya esta limpia", "", now);
      return;
    }
    savePet(p);
    playSound(SoundId::Clean);
    if (!p.durmiendo)
      playAnimation(AnimationId::Love);
    Serial.println("Accion: limpiar");
    goHome(p);
    return;
  }
  if (p.durmiendo || !empezarMinijuego(p)) {
    playSound(SoundId::Refuse);
    showMessage("AHORA NO", p.durmiendo ? "Esta dormida" : "Esta cansada", "", now);
    return;
  }
  game = selected == 1 ? GameId::Apples : GameId::Coins;
  startGame(game, now);
  show(View::Game, now);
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
      if (!b.plusLong)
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
      if (b.pwrPressed || now - viewSince >= MENU_TIMEOUT_MS) {
        goHome(p);
      } else if (b.bootPressed) {
        choose(p, now);
      } else if (b.plusPressed) {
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
