#include <Arduino_GFX_Library.h>
#include "display.h"
#include "config.h"
#include "animations.h"
#include "sprites/sprites.h"
#include "stage_art.h"
#include "baby_art.h"
#include "room_art.h"

static Arduino_DataBus* bus = new Arduino_ESP32SPI(PIN_LCD_DC, PIN_LCD_CS, PIN_LCD_SCK, PIN_LCD_MOSI, -1);
static Arduino_GFX* gfx = new Arduino_ST7789(bus, PIN_LCD_RST, 0, true, SCREEN_W, SCREEN_H);
static unsigned long lastRefresh = 0;
static int shownS = 100, shownF = 100, shownE = 100;
static uint16_t palette[256];
// Colores de la habitacion en la paleta, detras de los de los sprites: primero los de dia y luego los de noche.
constexpr int ROOM_FIRST = 16;
static uint8_t roomIndex[128];
static bool night = false;  // De noche mientras duerme
static void initPalette() {
  for (int i = 0; i < 256; i++)
    palette[i] = colorSprite(i);
  for (int i = 0; i < ROOM_COLOR_COUNT; i++) {
    palette[ROOM_FIRST + i] = ROOM_COLORS[i].day;
    palette[ROOM_FIRST + ROOM_COLOR_COUNT + i] = ROOM_COLORS[i].night;
    roomIndex[(uint8_t)ROOM_COLORS[i].key] = ROOM_FIRST + i;
  }
}

static const StageArt& stageArt(LifeStage stage) {
  return stage == LifeStage::Young ? ART_YOUNG : ART_ADULT;
}

// Lienzo con margen superior para el adorno de la cabeza.
constexpr int CANVAS_TOP = 16;
constexpr int CANVAS_H = SPRITE_H + CANVAS_TOP;
constexpr int PET_X = SPRITE_X, PET_Y = SPRITE_Y - CANVAS_TOP;  // Lugar del lienzo en la pantalla
constexpr int GROUND_Y = 97;  // Linea de los pies en el sprite: no se mueve al escalar
constexpr int CENTER_X = SPRITE_W / 2;
constexpr uint8_t OUTLINE = 3;  // Color del contorno
static uint8_t canvas[CANVAS_H * SPRITE_W];

// Rellena el lienzo con el trozo de habitacion que ocupa ese rectangulo de la pantalla.
static void composeRoom(int x0, int y0, int w, int h) {
  const int shift = night ? ROOM_COLOR_COUNT : 0;
  for (int y = 0; y < h; y++) {
    const char* row = ROOM_ART[(y0 + y - ROOM_Y) / ROOM_CELL];
    for (int x = 0; x < w; x++)
      canvas[y * w + x] = roomIndex[(uint8_t)row[(x0 + x) / ROOM_CELL]] + shift;
  }
}

// Dibuja un rectangulo de la habitacion, por franjas que caben en el lienzo.
static void drawRoom(int x, int y, int w, int h) {
  const int rows = (int)sizeof(canvas) / w;
  for (int done = 0; done < h; done += rows) {
    const int n = min(rows, h - done);
    composeRoom(x, y + done, w, n);
    gfx->drawIndexedBitmap(x, y + done, canvas, palette, w, n);
  }
}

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

static uint8_t babyColor(char c) {
  switch (c) {
    case 'Y': return 9;
    case 'W': return 10;
    case 'R': return 4;
    case 'B': return 5;
    case 'L': return 8;
    case 'O': return 6;
    case 'G': return 7;
    default: return 11;
  }
}

// Cada punto del dibujo ocupa cell x cell pixeles.
static void composeBaby(const BabyPose& pose, int cell) {
  const int x0 = CENTER_X - BABY_COLS * cell / 2;
  const int y0 = CANVAS_TOP + GROUND_Y - BABY_ROWS * cell - pose.lift;
  for (const BabyPart* part : pose.parts) {
    if (!part)
      break;
    for (int row = 0; row < BABY_ROWS && part->art[row]; row++)
      for (int col = 0; part->art[row][col]; col++) {
        const char c = part->art[row][col];
        if (c == '.')
          continue;
        const int px = x0 + (part->x + col) * cell, py = y0 + (part->y + row) * cell;
        for (int y = max(py, 0); y < min(py + cell, CANVAS_H); y++)
          for (int x = max(px, 0); x < min(px + cell, SPRITE_W); x++)
            canvas[y * SPRITE_W + x] = babyColor(c);
      }
  }
}

// Joven y adulta: sprite al tamano pedido con el adorno de su edad.
static void composeGrown(const uint8_t* s, const StageArt& art, int size) {
  for (int y = 0; y < CANVAS_H; y++) {
    const int sy = GROUND_Y + scaled(y - CANVAS_TOP - GROUND_Y, size);
    if (sy < 0 || sy >= SPRITE_H)
      continue;
    for (int x = 0; x < SPRITE_W; x++) {
      const int sx = CENTER_X + scaled(x - CENTER_X, size);
      if (sx >= 0 && sx < SPRITE_W && s[sy * SPRITE_W + sx])
        canvas[y * SPRITE_W + x] = s[sy * SPRITE_W + sx];
    }
  }
  drawOrnament(art);
}

constexpr int BABY_CELL = 4, BABY_CELL_MINI = 3;
constexpr int MINI_SIZE = 64;

// Compone en el lienzo la mascota de esa edad: a tamano normal sobre la habitacion, o de minijuego sobre transparente.
static void composePet(const AnimationFrame& frame, LifeStage stage, bool mini) {
  if (mini)
    memset(canvas, 0, sizeof(canvas));
  else
    composeRoom(PET_X, PET_Y, SPRITE_W, CANVAS_H);
  if (stage == LifeStage::Baby) {
    composeBaby(*frame.baby, mini ? BABY_CELL_MINI : BABY_CELL);
    return;
  }
  const StageArt& art = stageArt(stage);
  composeGrown(frame.sprite, art, mini ? MINI_SIZE : art.size);
}

static void drawPet(const AnimationFrame& frame, LifeStage stage) {
  composePet(frame, stage, false);
  gfx->drawIndexedBitmap(PET_X, PET_Y, canvas, palette, SPRITE_W, CANVAS_H);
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
static const char* const ART_DIRT[DIRT_ROWS] = {
    ".....KK.....", "....KMMK....", "...KMMMK....", "..KMMMMMK...", "..KMMMMMMK..",
    ".KMWKMWKMK..", ".KMWKMWKMMK.", "KMMMMMMMMMMK", "KMMMMMMMMMMK", ".KKKKKKKKKK."};
static int shownDirt = 0;

static void drawDirt(int amount) {
  shownDirt = amount;
  for (int i = 0; i < DIRT_MAX; i++) {
    const int x0 = 36 + i * 72;
    if (i >= amount) {
      drawRoom(x0, DIRT_Y, DIRT_COLS * 2, DIRT_ROWS * 2);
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
  // Se reserva ya: sin el lienzo no hay menu, y sin menu no hay controles.
  if (!beginOverlay())
    Serial.println("ERROR: sin memoria para el menu");
}

static void drawPetStatus(const Pet& p) {
  shownS = p.saciedad;
  shownF = p.felicidad;
  shownE = p.energia;
  gfx->fillRect(0, 0, SCREEN_W, ROOM_Y, RGB565_WHITE);
  foodIcon(5, 8);
  bar(23, 12, shownS);
  heartIcon(84, 8);
  bar(103, 12, shownF);
  energyIcon(168, 7);
  bar(186, 12, shownE);
}

// Todo menos las barras. La habitacion se dibuja alrededor de la mascota para que no parpadee.
static void drawScene(const Pet& p) {
  night = p.durmiendo;
  const int right = PET_X + SPRITE_W, bottom = PET_Y + CANVAS_H;
  drawRoom(0, ROOM_Y, SCREEN_W, PET_Y - ROOM_Y);
  drawRoom(0, PET_Y, PET_X, CANVAS_H);
  drawRoom(right, PET_Y, SCREEN_W - right, CANVAS_H);
  drawRoom(0, bottom, SCREEN_W, SCREEN_H - bottom);
  drawPet(currentFrame(), lifeStage(p));
  drawDirt(p.suciedad);
}

void updateDisplay(const Pet& p, unsigned long now) {
  static LifeStage shownStage = lifeStage(p);
  const bool grew = shownStage != lifeStage(p);
  shownStage = lifeStage(p);
  const bool frameChanged = animationFrameChanged();
  if (night != p.durmiendo)
    drawScene(p);
  else if (frameChanged || grew)
    drawPet(currentFrame(), shownStage);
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
  drawPetStatus(p);
  drawScene(p);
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

void drawMiniPet(const AnimationFrame& frame, LifeStage stage, int x, int groundY) {
  composePet(frame, stage, true);
  const int x0 = x - CENTER_X, y0 = groundY - CANVAS_TOP - GROUND_Y;
  for (int cy = 0; cy < CANVAS_H; cy++)
    for (int cx = 0; cx < SPRITE_W; cx++) {
      const uint8_t color = canvas[cy * SPRITE_W + cx];
      if (color)
        overlayCanvas->drawPixel(x0 + cx, y0 + cy, palette[color]);
    }
}
