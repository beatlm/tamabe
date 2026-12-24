#include <Arduino_GFX_Library.h>
#include "display.h"
#include "config.h"
#include "animations.h"
#include "sprites/sprites.h"
#include "stage_art.h"
#include "baby_art.h"
#include "room_art.h"
#include "dog.h"
#include "dog_art.h"
#include "pixel_art.h"

static Arduino_DataBus* bus = new Arduino_ESP32SPI(PIN_LCD_DC, PIN_LCD_CS, PIN_LCD_SCK, PIN_LCD_MOSI, -1);
static Arduino_GFX* gfx = new Arduino_ST7789(bus, PIN_LCD_RST, 0, true, SCREEN_W, SCREEN_H);
static unsigned long lastRefresh = 0;
static int shownS = 100, shownF = 100, shownE = 100;
static uint16_t palette[256];
// Colores de la habitacion en la paleta, detras de los de los sprites: primero los de dia y luego los de noche.
constexpr int ROOM_FIRST = 16;
// Despues, los de pixel_art, uno por letra de la A a la Z.
constexpr int ART_FIRST = 64;
static_assert(ROOM_FIRST + 2 * ROOM_COLOR_COUNT <= ART_FIRST, "Demasiados colores en la habitacion");
static uint8_t roomIndex[128];
static bool night = false;  // De noche mientras duerme
static void initPalette() {
  for (int i = 0; i < 256; i++)
    palette[i] = colorSprite(i);
  for (char c = 'A'; c <= 'Z'; c++)
    palette[ART_FIRST + c - 'A'] = artColor(c);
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
static uint8_t canvas[CANVAS_H * SPRITE_W];  // Solo la mascota; 0 es transparente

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

// Compone en el lienzo la mascota de esa edad, a tamano normal o de minijuego.
static void composePet(const AnimationFrame& frame, LifeStage stage, bool mini) {
  memset(canvas, 0, sizeof(canvas));
  if (stage == LifeStage::Baby) {
    composeBaby(*frame.baby, mini ? BABY_CELL_MINI : BABY_CELL);
    return;
  }
  const StageArt& art = stageArt(stage);
  composeGrown(frame.sprite, art, mini ? MINI_SIZE : art.size);
}

static const char* const* snack = ART_COOKIE;

void setSnack(const char* const* icon) {
  snack = icon;
}

// Comida de la tienda, a triple tamano, junto a la boca. Mordida le falta la parte de la izquierda.
static void composeSnack(Bite bite) {
  if (bite == Bite::None)
    return;
  constexpr int CELL = 3, Y = 86;
  const int x0 = bite == Bite::Beside ? 90 : 56;
  for (int y = 0; y < 8 * CELL; y++)
    for (int x = bite == Bite::Bitten ? 4 * CELL : 0; x < 8 * CELL; x++) {
      const char c = snack[y / CELL][x / CELL];
      if (c != '.')
        canvas[(Y + y) * SPRITE_W + x0 + x] = ART_FIRST + c - 'A';
    }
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

// Caca de 12x10 a doble tamano, con los colores de pixel_art.
constexpr int DIRT_X = 36, DIRT_STEP = 72;
constexpr int DIRT_COLS = 12, DIRT_ROWS = 10, DIRT_Y = 204;
static const char* const ART_DIRT[DIRT_ROWS] = {
    ".....KK.....", "....KNNK....", "...KNNNK....", "..KNNNNNK...", "..KNNNNNNK..",
    ".KNWKNWKNK..", ".KNWKNWKNNK.", "KNNNNNNNNNNK", "KNNNNNNNNNNK", ".KKKKKKKKKK."};
static int shownDirt = 0;

// La escena se pinta por capas en una franja en memoria y se envia ya terminada: nada parpadea al cruzarse.
struct Area {
  int x, y, w, h;
};
static uint8_t band[SPRITE_W * CANVAS_H];

static void composeRoom(const Area& a) {
  const int shift = night ? ROOM_COLOR_COUNT : 0;
  for (int y = 0; y < a.h; y++) {
    const char* row = ROOM_ART[(a.y + y - ROOM_Y) / ROOM_CELL];
    for (int x = 0; x < a.w; x++)
      band[y * a.w + x] = roomIndex[(uint8_t)row[(a.x + x) / ROOM_CELL]] + shift;
  }
}

// Dibujo de pixel_art a doble tamano, en (left, top) de la pantalla; solo la parte que cae en el area.
static void composeArt(const Area& a, const char* const* art, int cols, int rows, int left, int top, bool mirrored) {
  for (int y = max(a.y, top); y < min(a.y + a.h, top + rows * 2); y++)
    for (int x = max(a.x, left); x < min(a.x + a.w, left + cols * 2); x++) {
      const int col = (x - left) / 2;
      const char c = art[(y - top) / 2][mirrored ? cols - 1 - col : col];
      if (c != '.')
        band[(y - a.y) * a.w + x - a.x] = ART_FIRST + c - 'A';
    }
}

static void composePetLayer(const Area& a) {
  for (int y = max(a.y, PET_Y); y < min(a.y + a.h, PET_Y + CANVAS_H); y++)
    for (int x = max(a.x, PET_X); x < min(a.x + a.w, PET_X + SPRITE_W); x++) {
      const uint8_t color = canvas[(y - PET_Y) * SPRITE_W + x - PET_X];
      if (color)
        band[(y - a.y) * a.w + x - a.x] = color;
    }
}

constexpr int BED_X = 4, BED_Y = 120;  // Junto a la pared, bajo la ventana
constexpr int DOG_W = DOG_COLS * 2, DOG_H = DOG_ROWS * 2;
static DogView shownDog{nullptr, 0, 0, false};
static bool bedShown = false;

// Pinta un trozo de la escena con todo lo que hay en el, de atras hacia delante.
static void drawArea(const Area& whole) {
  const int rows = (int)sizeof(band) / whole.w;
  for (int done = 0; done < whole.h; done += rows) {
    const Area a{whole.x, whole.y + done, whole.w, min(rows, whole.h - done)};
    composeRoom(a);
    if (bedShown)
      composeArt(a, night ? ART_BED_ASLEEP : ART_BED, BED_COLS, BED_ROWS, BED_X, BED_Y, false);
    const bool dogBehind = shownDog.feet < SPRITE_Y + GROUND_Y;
    if (!dogBehind)
      composePetLayer(a);
    if (shownDog.art)
      composeArt(a, shownDog.art, DOG_COLS, DOG_ROWS, shownDog.x, shownDog.feet - DOG_H, shownDog.mirrored);
    if (dogBehind)
      composePetLayer(a);
    for (int i = 0; i < shownDirt; i++)
      composeArt(a, ART_DIRT, DIRT_COLS, DIRT_ROWS, DIRT_X + i * DIRT_STEP, DIRT_Y, false);
    gfx->drawIndexedBitmap(a.x, a.y, band, palette, a.w, a.h);
  }
}

static void composeCurrentPet(LifeStage stage) {
  const AnimationFrame frame = currentFrame();
  composePet(frame, stage, false);
  composeSnack(frame.bite);
}

// Repinta de una vez donde estaba el perro y donde esta ahora.
static void moveDog() {
  const DogView before = shownDog;
  shownDog = dogView();
  if (!shownDog.art || !before.art)
    return;  // Aparece o desaparece con la escena entera
  if (before.art == shownDog.art && before.x == shownDog.x && before.feet == shownDog.feet)
    return;
  const int x = min(before.x, shownDog.x), y = min(before.feet, shownDog.feet) - DOG_H;
  drawArea({x, y, max(before.x, shownDog.x) + DOG_W - x, max(before.feet, shownDog.feet) - y});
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

// Todo menos las barras.
static void drawScene(const Pet& p) {
  night = p.durmiendo;
  bedShown = p.perro == Dog::Out;
  shownDirt = p.suciedad;
  updateDog(p, millis());
  shownDog = dogView();
  composeCurrentPet(lifeStage(p));
  drawArea({0, ROOM_Y, SCREEN_W, SCREEN_H - ROOM_Y});
}

void updateDisplay(const Pet& p, unsigned long now) {
  static LifeStage shownStage = lifeStage(p);
  const bool grew = shownStage != lifeStage(p);
  shownStage = lifeStage(p);
  const bool frameChanged = animationFrameChanged();
  if (night != p.durmiendo) {
    drawScene(p);
  } else {
    if (frameChanged || grew) {
      composeCurrentPet(shownStage);
      drawArea({PET_X, PET_Y, SPRITE_W, CANVAS_H});
    }
    if (shownDirt != p.suciedad) {
      shownDirt = p.suciedad;
      drawArea({DIRT_X, DIRT_Y, (DIRT_MAX - 1) * DIRT_STEP + DIRT_COLS * 2, DIRT_ROWS * 2});
    }
    updateDog(p, now);
    moveDog();
  }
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

void drawDogPreview(int x, int y, int cell) {
  for (int row = 0; row < DOG_ROWS; row++)
    for (int col = 0; col < DOG_COLS; col++)
      if (ART_DOG[row][col] != '.')
        overlayCanvas->fillRect(x + col * cell, y + row * cell, cell, cell, artColor(ART_DOG[row][col]));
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
