#include <Arduino_GFX_Library.h>
#include "menu.h"
#include "animations.h"
#include "behavior.h"
#include "config.h"
#include "display.h"
#include "games.h"
#include "pixel_art.h"
#include "shop.h"
#include "sound.h"
#include "storage.h"

enum class View : uint8_t { Home, Menu, Food, Extras, Message, Game };
constexpr unsigned long MENU_TIMEOUT_MS = 20000, MESSAGE_MIN_MS = 600;
enum class Option : uint8_t { Cure, Feed, Sleep, Clean, Apples, Coins, Extras };
struct OptionDef {
  Option id;
  const char* name;
  const char* const* icon;
};
static const OptionDef OPTIONS[] = {
    {Option::Cure, "Curar", ART_MEDICINE},  // Solo aparece si esta enferma
    {Option::Feed, "Alimentar", ART_APPLE}, {Option::Sleep, "Dormir", ART_MOON},
    {Option::Clean, "Limpiar", ART_BROOM},  {Option::Apples, "Manzanas", ART_TREE},
    {Option::Coins, "Carrera", ART_COIN},   {Option::Extras, "Complementos", ART_GIFT},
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

// Titulo a la izquierda y monedas a la derecha.
static void drawHeader(const char* title, const Pet& p) {
  Arduino_GFX* g = overlay();
  g->fillScreen(C_WHITE);
  g->setTextSize(2);
  g->setTextColor(C_INK);
  g->setCursor(20, 10);
  g->print(title);
  char text[12];
  snprintf(text, sizeof(text), "%u", (unsigned)p.monedas);
  const int coinsX = 220 - (int)strlen(text) * 12;
  g->setCursor(coinsX, 10);
  g->print(text);
  drawArt(ART_COIN, coinsX - 22, 9);
}

// Fila de una lista; note va a la derecha y puede ser "".
static void drawRow(int y, bool active, const char* const* icon, const char* name, const char* note) {
  Arduino_GFX* g = overlay();
  if (active) {
    g->fillRect(14, y, 212, 28, C_PINK);
    g->fillRect(18, y + 3, 22, 22, C_WHITE);
  }
  drawArt(icon, 21, y + 6);
  g->setTextSize(2);
  g->setTextColor(active ? C_WHITE : C_INK);
  g->setCursor(52, y + 7);
  g->print(name);
  g->setCursor(220 - (int)strlen(note) * 12, y + 7);
  g->print(note);
}

static bool available(int option, const Pet& p) {
  return OPTIONS[option].id != Option::Cure || p.enferma;
}

static void drawMenu(const Pet& p) {
  drawHeader("MENU", p);
  const int step = p.enferma ? 27 : 30;  // Con una opcion mas, las filas se juntan
  int y = p.enferma ? 32 : 34;
  for (int i = 0; i < OPTION_COUNT; i++) {
    if (!available(i, p))
      continue;
    const bool wakes = OPTIONS[i].id == Option::Sleep && p.durmiendo;
    drawRow(y, i == selected, wakes ? ART_SUN : OPTIONS[i].icon, wakes ? "Despertar" : OPTIONS[i].name, "");
    y += step;
  }
  centered("BOOT siguiente  PWR elegir  PLUS salir", 224, 1, C_GRAY);
  flushOverlay();
}

static void drawFood(const Pet& p) {
  drawHeader("COMIDA", p);
  char text[12];
  for (int i = 0; i < FOOD_COUNT; i++) {
    snprintf(text, sizeof(text), "%u", (unsigned)FOODS[i].price);
    drawRow(38 + i * 36, i == selected, FOODS[i].icon, FOODS[i].name, FOODS[i].price ? text : "Gratis");
  }
  // Lo que suma la comida elegida
  Arduino_GFX* g = overlay();
  g->setTextColor(C_INK);
  drawArt(ART_APPLE, 52, 192);
  snprintf(text, sizeof(text), "+%u", FOODS[selected].saciedad);
  g->setCursor(74, 193);
  g->print(text);
  drawArt(ART_HEART, 136, 193);
  snprintf(text, sizeof(text), "+%u", FOODS[selected].felicidad);
  g->setCursor(158, 193);
  g->print(text);
  centered("BOOT siguiente  PWR elegir  PLUS volver", 224, 1, C_GRAY);
  flushOverlay();
}

static void drawExtras(const Pet& p) {
  drawHeader("TIENDA", p);
  char price[12];
  snprintf(price, sizeof(price), "%u", (unsigned)DOG_PRICE);
  drawRow(38, true, ART_DOG_FACE, "Perro",
          p.perro == Dog::None  ? price
          : p.perro == Dog::Out ? "Guardar"
                                : "Sacar");
  drawDogPreview(68, 92, 4);
  centered("Perro salchicha", 170, 2, C_INK);
  centered("PWR elegir  PLUS volver", 224, 1, C_GRAY);
  flushOverlay();
}

static void openList(View v, const Pet& p, unsigned long now) {
  selected = 0;
  playSound(SoundId::Menu);
  show(v, now);
  if (v == View::Food)
    drawFood(p);
  else
    drawExtras(p);
}

static void openMenu(Option option, const Pet& p, unsigned long now) {
  selected = 0;
  while (OPTIONS[selected].id != option)
    selected++;
  playSound(SoundId::Menu);
  show(View::Menu, now);
  drawMenu(p);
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

// Cobra, o avisa de cuanto falta y devuelve false.
static bool charge(Pet& p, uint16_t price, unsigned long now) {
  if (pagar(p, price))
    return true;
  char text[24];
  snprintf(text, sizeof(text), "Te faltan %u", (unsigned)(price - p.monedas));
  playSound(SoundId::Refuse);
  showMessage("SIN MONEDAS", text, "", now);
  return false;
}

static void chooseFood(Pet& p, unsigned long now) {
  const Food& food = FOODS[selected];
  // No deja gastar monedas si no va a servir de nada.
  if (food.price > 0 && p.saciedad == 100 && p.felicidad == 100) {
    refuse("Esta llena", now);
    return;
  }
  if (!charge(p, food.price, now))
    return;
  alimentar(p, food.saciedad, food.felicidad);
  if (food.price > 0) {
    savePet(p);
    setSnack(food.icon);
  }
  playAnimation(food.price > 0 ? AnimationId::Snack : AnimationId::Eat);
  playSound(SoundId::Eat);
  Serial.println("Accion: alimentar");
  goHome(p);
}

// La primera vez lo compra; despues lo guarda o lo saca.
static void chooseDog(Pet& p, unsigned long now) {
  if (p.perro == Dog::None) {
    if (!charge(p, DOG_PRICE, now))
      return;
    p.perro = Dog::Out;
    playSound(SoundId::Love);
    if (!p.durmiendo)
      playAnimation(AnimationId::Love);
    Serial.println("Comprado: perro salchicha");
  } else {
    p.perro = p.perro == Dog::Out ? Dog::Hidden : Dog::Out;
    playSound(SoundId::Menu);
  }
  savePet(p);
  goHome(p);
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

static void cure(Pet& p) {
  curar(p);
  savePet(p);
  playSound(SoundId::Love);
  if (!p.durmiendo)
    playAnimation(AnimationId::Love);
  Serial.println("Accion: curar");
}

static void choose(Pet& p, unsigned long now) {
  const Option option = OPTIONS[selected].id;
  // Dormida no come ni juega.
  if (p.durmiendo && (option == Option::Feed || option == Option::Apples || option == Option::Coins)) {
    refuse("Esta dormida", now);
    return;
  }
  switch (option) {
    case Option::Cure: cure(p); break;
    case Option::Feed: openList(View::Food, p, now); return;
    case Option::Extras: openList(View::Extras, p, now); return;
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
        refuse(p.enferma ? "Esta enferma" : "Esta cansada", now);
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
      openMenu(p.enferma ? Option::Cure : Option::Feed, p, now);
      break;
    case View::Food:
      if (now - viewSince >= MENU_TIMEOUT_MS) {
        goHome(p);
      } else if (b.plusPressed) {
        openMenu(Option::Feed, p, now);
      } else if (b.pwrPressed) {
        chooseFood(p, now);
      } else if (b.bootPressed) {
        selected = (selected + 1) % FOOD_COUNT;
        playSound(SoundId::Menu);
        show(View::Food, now);
        drawFood(p);
      }
      break;
    case View::Extras:
      if (now - viewSince >= MENU_TIMEOUT_MS)
        goHome(p);
      else if (b.plusPressed)
        openMenu(Option::Extras, p, now);
      else if (b.pwrPressed)
        chooseDog(p, now);
      break;
    case View::Menu:
      if (b.plusPressed || now - viewSince >= MENU_TIMEOUT_MS) {
        goHome(p);
      } else if (b.pwrPressed) {
        choose(p, now);
      } else if (b.bootPressed) {
        do
          selected = (selected + 1) % OPTION_COUNT;
        while (!available(selected, p));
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
