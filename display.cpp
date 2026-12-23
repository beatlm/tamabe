#include <Arduino_GFX_Library.h>
#include "display.h"
#include "config.h"
#include "animations.h"
#include "sprites/sprites.h"

static Arduino_DataBus* bus = new Arduino_ESP32SPI(PIN_LCD_DC, PIN_LCD_CS, PIN_LCD_SCK, PIN_LCD_MOSI, -1);
static Arduino_GFX* gfx = new Arduino_ST7789(bus, PIN_LCD_RST, 0, true, SCREEN_W, SCREEN_H);
static unsigned long lastRefresh = 0;
static int shownS = 100, shownF = 100, shownE = 100;
static uint16_t palette[256];
static void initPalette() {
  for (int i = 0; i < 256; i++)
    palette[i] = colorSprite(i);
}

// Envia el sprite en un solo bloque; GFX no modifica los datos, solo pide un puntero no const.
static void drawSprite(const uint8_t* s) {
  if (!s)
    return;
  gfx->drawIndexedBitmap(SPRITE_X, SPRITE_Y, const_cast<uint8_t*>(s), palette, SPRITE_W, SPRITE_H);
}

static uint16_t levelColor(int v) {
  if (v <= LEVEL_CRITICAL)
    return RGB565(232, 40, 40);
  if (v <= LEVEL_LOW)
    return RGB565(248, 156, 24);
  return RGB565(35, 45, 55);
}

static void foodIcon(int x, int y) {
  uint16_t red = RGB565(230, 45, 55), green = RGB565(30, 150, 65), dark = RGB565(50, 35, 30);
  gfx->fillRect(x + 4, y + 3, 8, 10, red);
  gfx->fillRect(x + 2, y + 5, 12, 6, red);
  gfx->fillRect(x + 7, y, 2, 4, dark);
  gfx->fillRect(x + 9, y + 1, 5, 3, green);
}

static void heartIcon(int x, int y) {
  uint16_t c = RGB565(235, 55, 115);
  gfx->fillRect(x + 2, y + 3, 5, 5, c);
  gfx->fillRect(x + 9, y + 3, 5, 5, c);
  gfx->fillRect(x, y + 5, 16, 5, c);
  gfx->fillRect(x + 3, y + 10, 10, 3, c);
  gfx->fillRect(x + 6, y + 13, 4, 2, c);
}

static void energyIcon(int x, int y) {
  uint16_t c = RGB565(250, 190, 20);
  gfx->fillTriangle(x + 9, y, x + 3, y + 9, x + 8, y + 9, c);
  gfx->fillTriangle(x + 7, y + 7, x + 13, y + 7, x + 5, y + 16, c);
}

static void bar(int x, int y, int value) {
  int lit = (value + 19) / 20;
  uint16_t c = levelColor(value);
  for (int i = 0; i < 5; i++) {
    int bx = x + i * 7;
    gfx->drawRect(bx, y, 5, 8, RGB565(150, 150, 150));
    gfx->fillRect(bx + 1, y + 1, 3, 6, i < lit ? c : RGB565_WHITE);
  }
}

static void approach(int& shown, int target) {
  if (shown < target)
    shown++;
  else if (shown > target)
    shown--;
}

// Redibuja una barra solo si su valor ha cambiado, sin borrar antes la franja (evita el parpadeo).
static void updateBar(int x, int& shown, int target) {
  int before = shown;
  approach(shown, target);
  if (shown != before)
    bar(x, 12, shown);
}

void initDisplay() {
  initPalette();
  if (!gfx->begin())
    Serial.println("ERROR: no se pudo iniciar la pantalla");
  pinMode(PIN_LCD_BL, OUTPUT);
  digitalWrite(PIN_LCD_BL, HIGH);
  gfx->fillScreen(RGB565_WHITE);
}

void drawPetStatus(const Pet& p) {
  shownS = p.saciedad;
  shownF = p.felicidad;
  shownE = p.energia;
  gfx->fillRect(0, 0, SCREEN_W, 34, RGB565_WHITE);
  foodIcon(5, 8);
  bar(23, 12, shownS);
  heartIcon(84, 8);
  bar(103, 12, shownF);
  energyIcon(168, 7);
  bar(186, 12, shownE);
}

void updateDisplay(const Pet& p, unsigned long now) {
  if (animationFrameChanged())
    drawSprite(currentSprite());
  if (now - lastRefresh >= UI_REFRESH_MS) {
    lastRefresh = now;
    updateBar(23, shownS, p.saciedad);
    updateBar(103, shownF, p.felicidad);
    updateBar(186, shownE, p.energia);
  }
}
