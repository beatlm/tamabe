#include <Arduino_GFX_Library.h>
#include "games.h"
#include "animations.h"
#include "config.h"
#include "display.h"
#include "game_art.h"
#include "pixel_art.h"
#include "sound.h"

constexpr unsigned long FRAME_MS = 40, GAME_MS = 45000, HURT_MS = 1000, HAPPY_MS = 300;
constexpr int LIVES = 3, MAX_ITEMS = 10;
constexpr int PET_HALF = 15, PET_TALL = 38;  // Zona de contacto de la mascota
constexpr int ITEM_HALF = 8;

// Manzanas
constexpr int APPLES_GROUND = 222;
constexpr float WALK_SPEED = 180;  // Pixeles por segundo
constexpr int WORM_PERCENT = 30;

// Monedas
constexpr int COINS_GROUND = 190, RUNNER_X = 50;
constexpr float JUMP_SPEED = 340, GRAVITY = 950;
constexpr unsigned long JUMP_BUFFER_MS = 120;  // Admite pulsar un poco antes de tocar el suelo

enum class Kind : uint8_t { None, Apple, Worm, Coin, Rock };
struct Item {
  Kind kind;
  float x, y;  // Centro
};

static GameId id;
static Item items[MAX_ITEMS];
static int score = 0, lives = 0;
static float travelled = 0;  // Pixeles recorridos en Carrera, para mover el paisaje
static float petX = 0, petY = 0, petSpeedY = 0;  // petY: altura sobre el suelo
static unsigned long startedAt = 0, lastFrame = 0, nextSpawn = 0, nextRock = 0, lastRock = 0;
static unsigned long hurtUntil = 0, happyUntil = 0, jumpUntil = 0;

static const uint16_t C_WHITE = RGB565(255, 255, 255), C_INK = RGB565(25, 18, 33), C_GREEN = RGB565(29, 143, 79),
                      C_LIME = RGB565(140, 200, 70), C_SKY = RGB565(166, 218, 246), C_TRUNK = RGB565(160, 112, 72);

static void addItem(Kind kind, float x, float y) {
  for (Item& item : items)
    if (item.kind == Kind::None) {
      item = {kind, x, y};
      return;
    }
}

void startGame(GameId game, unsigned long now) {
  id = game;
  for (Item& item : items)
    item.kind = Kind::None;
  score = 0;
  lives = LIVES;
  petX = game == GameId::Apples ? SCREEN_W / 2 : RUNNER_X;
  petY = petSpeedY = travelled = 0;
  startedAt = lastFrame = now;
  hurtUntil = happyUntil = jumpUntil = now;
  nextSpawn = now + 600;
  nextRock = now + 1800;
  lastRock = now;
}

int gameScore() {
  return score;
}

static bool before(unsigned long now, unsigned long limit) {
  return (long)(limit - now) > 0;
}

static void collect(unsigned long now) {
  score++;
  happyUntil = now + HAPPY_MS;
  playSound(SoundId::Coin);
}

// Tras un golpe es invulnerable un momento.
static void hurt(unsigned long now) {
  if (before(now, hurtUntil))
    return;
  lives--;
  hurtUntil = now + HURT_MS;
  playSound(SoundId::Hit);
}

static void stepApples(const Buttons& b, float dt, float seconds, unsigned long now) {
  if (b.bootHeld != b.plusHeld)
    petX += (b.plusHeld ? WALK_SPEED : -WALK_SPEED) * dt;
  petX = constrain(petX, 22.0f, SCREEN_W - 22.0f);
  if (!before(now, nextSpawn)) {
    addItem(random(100) < WORM_PERCENT ? Kind::Worm : Kind::Apple, random(14, SCREEN_W - 14), 34);
    nextSpawn = now + (unsigned long)(900 - 10 * seconds);
  }
  const float speed = 75 + 2 * seconds;
  for (Item& item : items) {
    if (item.kind == Kind::None)
      continue;
    item.y += speed * dt;
    // Las manzanas se cogen con facilidad; el gusano tiene que dar de lleno.
    const int reach = PET_HALF + (item.kind == Kind::Apple ? ITEM_HALF : 2);
    const bool touching = fabsf(item.x - petX) < reach &&
                          item.y + ITEM_HALF > APPLES_GROUND - PET_TALL && item.y < APPLES_GROUND;
    if (touching) {
      if (item.kind == Kind::Apple)
        collect(now);
      else
        hurt(now);
      item.kind = Kind::None;
    } else if (item.y > APPLES_GROUND - ITEM_HALF) {
      item.kind = Kind::None;
    }
  }
}

static void stepCoins(const Buttons& b, float dt, float seconds, unsigned long now) {
  if (b.bootPressed || b.plusPressed)
    jumpUntil = now + JUMP_BUFFER_MS;
  if (petY <= 0 && before(now, jumpUntil)) {
    petSpeedY = JUMP_SPEED;
    jumpUntil = now;
  }
  petY += petSpeedY * dt - GRAVITY * dt * dt / 2;
  petSpeedY -= GRAVITY * dt;
  if (petY <= 0)
    petY = petSpeedY = 0;

  if (!before(now, nextRock)) {
    addItem(Kind::Rock, SCREEN_W + 10, COINS_GROUND - ITEM_HALF);
    lastRock = now;
    nextRock = now + random(1300, 2300);
  }
  if (!before(now, nextSpawn)) {
    // Cerca de una piedra la moneda va arriba, para no obligar a chocar.
    const bool high = now - lastRock < 350 || before(nextRock, now + 350) || random(2);
    addItem(Kind::Coin, SCREEN_W + 10, COINS_GROUND - (high ? 66 : 12));
    nextSpawn = now + random(600, 1100);
  }
  const float speed = 120 + 1.5f * seconds;
  travelled += speed * dt;
  for (Item& item : items) {
    if (item.kind == Kind::None)
      continue;
    item.x -= speed * dt;
    const float feet = COINS_GROUND - petY;
    if (item.kind == Kind::Rock) {
      if (fabsf(item.x - petX) < PET_HALF + 5 && feet > COINS_GROUND - 2 * ITEM_HALF + 3)
        hurt(now);
    } else if (fabsf(item.x - petX) < PET_HALF + ITEM_HALF && item.y + ITEM_HALF > feet - PET_TALL &&
               item.y - ITEM_HALF < feet) {
      collect(now);
      item.kind = Kind::None;
      continue;
    }
    if (item.x < -ITEM_HALF)
      item.kind = Kind::None;
  }
}

static uint16_t landColor(char c) {
  switch (c) {
    case 'c': return C_WHITE;
    case 'z': return RGB565(222, 238, 250);
    case 'i': return RGB565(178, 222, 196);
    case 'j': return RGB565(156, 210, 156);
    case 'd': return RGB565(112, 176, 58);
    case 'x': return RGB565(255, 236, 244);
    case 'y': return RGB565(248, 174, 36);
    case 'v': return RGB565(44, 120, 66);
    default: return RGB565(76, 164, 84);
  }
}

// Pinta una capa del paisaje, desplazada hacia la izquierda y repetida hasta llenar el ancho.
static void drawLayer(const char* const* art, int rows, int cols, int y, int scroll) {
  const int first = scroll / LAND_CELL, offset = scroll % LAND_CELL;
  constexpr int VISIBLE = SCREEN_W / LAND_CELL + 1;
  for (int row = 0; row < rows; row++)
    for (int col = 0; col < VISIBLE;) {
      const char c = art[row][(first + col) % cols];
      int run = 1;  // Junta los cuadros seguidos del mismo color
      while (col + run < VISIBLE && art[row][(first + col + run) % cols] == c)
        run++;
      if (c != '.')
        overlay()->fillRect(col * LAND_CELL - offset, y + row * LAND_CELL, run * LAND_CELL, LAND_CELL, landColor(c));
      col += run;
    }
}

// Lo lejano se mueve mas despacio que el suelo.
static void drawLandscape(int ground, float seconds) {
  Arduino_GFX* g = overlay();
  g->fillScreen(C_SKY);
  drawLayer(ART_CLOUDS, CLOUD_ROWS, LAND_COLS, id == GameId::Apples ? 56 : 36, (int)(seconds * 4 + travelled * 0.08f));
  drawLayer(ART_HILLS, HILL_ROWS, LAND_COLS, ground - HILL_ROWS * LAND_CELL, (int)(travelled * 0.3f));
  if (id == GameId::Apples) {
    g->fillRect(0, 24, 8, ground - 24, C_TRUNK);
    g->fillRect(SCREEN_W - 8, 24, 8, ground - 24, C_TRUNK);
  }
  g->fillRect(0, ground, SCREEN_W, 4, C_GREEN);
  g->fillRect(0, ground + 4, SCREEN_W, SCREEN_H - ground - 4, C_LIME);
  drawLayer(ART_GRASS, GRASS_ROWS, LAND_COLS, ground + 6, (int)travelled);
}

static void draw(LifeStage stage, float seconds, unsigned long now) {
  Arduino_GFX* g = overlay();
  const int ground = id == GameId::Apples ? APPLES_GROUND : COINS_GROUND;
  drawLandscape(ground, seconds);
  for (const Item& item : items) {
    const int x = (int)item.x - ITEM_HALF, y = (int)item.y - ITEM_HALF;
    switch (item.kind) {
      case Kind::Apple: drawArt(ART_APPLE, x, y); break;
      case Kind::Worm: drawArt(ART_WORM, x, y); break;
      case Kind::Coin: drawArt(ART_COIN, x, y); break;
      case Kind::Rock: drawArt(ART_ROCK, x, y); break;
      default: break;
    }
  }
  if (id == GameId::Apples)
    drawLayer(ART_LEAVES, LEAVES_ROWS, LEAVES_COLS, 24, 0);
  const bool isHurt = before(now, hurtUntil);
  const AnimationId face = isHurt                      ? AnimationId::Sad
                           : before(now, happyUntil) || petY > 0 ? AnimationId::Blink
                                                       : AnimationId::Idle;
  if (!isHurt || (now / 100) % 2)  // Parpadea mientras es invulnerable
    drawMiniPet(animationFrame(face), stage, (int)petX, ground - (int)petY);

  g->fillRect(0, 0, SCREEN_W, 24, C_WHITE);
  for (int i = 0; i < lives; i++)
    drawArt(ART_HEART, 6 + i * 20, 5);
  char text[12];
  g->setTextSize(2);
  g->setTextColor(C_INK);
  snprintf(text, sizeof(text), "%d s", (int)(GAME_MS / 1000 - seconds));
  g->setCursor(100, 5);
  g->print(text);
  drawArt(id == GameId::Apples ? ART_APPLE : ART_COIN, 172, 4);
  snprintf(text, sizeof(text), "%d", score);
  g->setCursor(194, 5);
  g->print(text);
  flushOverlay();
}

bool updateGame(const Buttons& b, LifeStage stage, unsigned long now) {
  // El salto se anota al instante, aunque aun no toque dibujar.
  static Buttons pending{};
  pending.bootPressed |= b.bootPressed;
  pending.plusPressed |= b.plusPressed;
  if (b.pwrPressed) {
    pending = Buttons{};
    return true;
  }
  if (now - lastFrame < FRAME_MS)
    return false;
  const float dt = min(now - lastFrame, 100UL) / 1000.0f;
  lastFrame = now;
  pending.bootHeld = b.bootHeld;
  pending.plusHeld = b.plusHeld;
  const float seconds = (now - startedAt) / 1000.0f;
  if (id == GameId::Apples)
    stepApples(pending, dt, seconds, now);
  else
    stepCoins(pending, dt, seconds, now);
  pending = Buttons{};
  if (lives <= 0 || now - startedAt >= GAME_MS)
    return true;
  draw(stage, seconds, now);
  return false;
}
