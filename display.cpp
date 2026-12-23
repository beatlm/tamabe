#include <Arduino_GFX_Library.h>
#include "display.h"
#include "config.h"
#include "animations.h"
#include "sprites/sprites.h"
#include "stage_art.h"

static Arduino_DataBus* bus = new Arduino_ESP32SPI(PIN_LCD_DC, PIN_LCD_CS, PIN_LCD_SCK, PIN_LCD_MOSI, -1);
static Arduino_GFX* gfx = new Arduino_ST7789(bus, PIN_LCD_RST, 0, true, SCREEN_W, SCREEN_H);
static unsigned long lastRefresh = 0;
static int shownS = 100, shownF = 100, shownE = 100;
static uint16_t palette[256];
static void initPalette() {
  for (int i = 0; i < 256; i++)
    palette[i] = colorSprite(i);
}

static const StageArt& stageArt(LifeStage stage) {
  switch (stage) {
    case LifeStage::Baby: return ART_BABY;
    case LifeStage::Young: return ART_YOUNG;
    default: return ART_ADULT;
  }
}

// Lienzo con margen superior para el adorno de la cabeza.
constexpr int CANVAS_TOP = 16;
constexpr int CANVAS_H = SPRITE_H + CANVAS_TOP;
constexpr int GROUND_Y = 97;  // Linea de los pies en el sprite: no se mueve al escalar
constexpr int CENTER_X = SPRITE_W / 2;
constexpr uint8_t OUTLINE = 3;  // Color del contorno
static uint8_t canvas[CANVAS_H * SPRITE_W];

// Division con redondeo hacia abajo, tambien con negativos.
static int scaled(int distance, int size) {
  const int n = distance * SPRITE_W;
  return n >= 0 ? n / size : -((-n + size - 1) / size);
}

static void drawOrnament(const StageArt& art) {
  int top = 0;
  while (top < CANVAS_H && canvas[top * SPRITE_W + CENTER_X] != OUTLINE)
    top++;
  const int x0 = CENTER_X - (int)strlen(art.art[0]) / 2, y0 = top - art.rows + 2;
  if (top == CANVAS_H || y0 < 0)
    return;
  for (int y = 0; y < art.rows; y++)
    for (int x = 0; art.art[y][x]; x++)
      if (art.art[y][x] != '.')
        canvas[(y0 + y) * SPRITE_W + x0 + x] = art.art[y][x] - '0';
}

// Compone en el lienzo la mascota con el tamano pedido y el adorno de su edad.
static void composePet(const uint8_t* s, const StageArt& art, int size) {
  memset(canvas, 0, sizeof(canvas));
  for (int y = 0; y < CANVAS_H; y++) {
    const int sy = GROUND_Y + scaled(y - CANVAS_TOP - GROUND_Y, size);
    if (sy < 0 || sy >= SPRITE_H)
      continue;
    for (int x = 0; x < SPRITE_W; x++) {
      const int sx = CENTER_X + scaled(x - CENTER_X, size);
      if (sx >= 0 && sx < SPRITE_W)
        canvas[y * SPRITE_W + x] = s[sy * SPRITE_W + sx];
    }
  }
  drawOrnament(art);
}

static void drawSprite(const uint8_t* s, LifeStage stage) {
  if (!s)
    return;
  const StageArt& art = stageArt(stage);
  composePet(s, art, art.size);
  gfx->drawIndexedBitmap(SPRITE_X, SPRITE_Y - CANVAS_TOP, canvas, palette, SPRITE_W, CANVAS_H);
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

// Caca de 12x10 a doble tamano. K contorno, M marron, W blanco.
constexpr int DIRT_COLS = 12, DIRT_ROWS = 10, DIRT_Y = 204;
static const char* const ART_DIRT[DIRT_ROWS] = {".....KK.....", "....KMMK....", "...KMMMK....", "..KMMMMMK...",
                                                "..KMMMMMMK..", ".KMWKMWKMK..", ".KMWKMWKMMK.", "KMMMMMMMMMMK",
                                                "KMMMMMMMMMMK", ".KKKKKKKKKK."};
static int shownDirt = 0;

static void drawDirt(int amount) {
  shownDirt = amount;
  for (int i = 0; i < DIRT_MAX; i++) {
    const int x0 = 36 + i * 72;
    if (i >= amount) {
      gfx->fillRect(x0, DIRT_Y, DIRT_COLS * 2, DIRT_ROWS * 2, RGB565_WHITE);
      continue;
    }
    for (int y = 0; y < DIRT_ROWS; y++)
      for (int x = 0; x < DIRT_COLS; x++) {
        const char c = ART_DIRT[y][x];
        if (c != '.')
          gfx->fillRect(x0 + x * 2, DIRT_Y + y * 2, 2, 2,
                        c == 'M'   ? RGB565(150, 90, 45)
                        : c == 'W' ? RGB565_WHITE
                                   : RGB565(25, 18, 33));
      }
  }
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
  static LifeStage shownStage = lifeStage(p);
  const bool grew = shownStage != lifeStage(p);
  shownStage = lifeStage(p);
  if (animationFrameChanged() || grew)
    drawSprite(currentSprite(), shownStage);
  if (shownDirt != p.suciedad)
    drawDirt(p.suciedad);
  if (now - lastRefresh >= UI_REFRESH_MS) {
    lastRefresh = now;
    updateBar(23, shownS, p.saciedad);
    updateBar(103, shownF, p.felicidad);
    updateBar(186, shownE, p.energia);
  }
}

void drawHome(const Pet& p) {
  gfx->fillScreen(RGB565_WHITE);
  drawPetStatus(p);
  drawSprite(currentSprite(), lifeStage(p));
  drawDirt(p.suciedad);
}

static Arduino_Canvas_Indexed* overlayCanvas = nullptr;

bool beginOverlay() {
  if (overlayCanvas)
    return true;
  overlayCanvas = new Arduino_Canvas_Indexed(SCREEN_W, SCREEN_H, gfx);
  if (overlayCanvas->begin(GFX_SKIP_OUTPUT_BEGIN))
    return true;
  delete overlayCanvas;
  overlayCanvas = nullptr;
  return false;
}

Arduino_GFX* overlay() {
  return overlayCanvas;
}

void flushOverlay() {
  overlayCanvas->flush();
}

constexpr int MINI_SIZE = 64;

void drawMiniPet(const uint8_t* sprite, LifeStage stage, int x, int groundY) {
  composePet(sprite, stageArt(stage), MINI_SIZE);
  const int x0 = x - CENTER_X, y0 = groundY - CANVAS_TOP - GROUND_Y;
  for (int cy = 0; cy < CANVAS_H; cy++)
    for (int cx = 0; cx < SPRITE_W; cx++) {
      const uint8_t color = canvas[cy * SPRITE_W + cx];
      if (color)
        overlayCanvas->drawPixel(x0 + cx, y0 + cy, palette[color]);
    }
}
