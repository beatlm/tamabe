#include "dog.h"
#include "dog_art.h"

// Recorrido: un ovalo por el suelo que pasa por delante y por detras de la mascota.
constexpr float PATH_X = 94, PATH_RADIUS_X = 88, PATH_FEET = 175, PATH_RADIUS_Y = 25;
constexpr float START_ANGLE = 3.5f;  // Sale del lado de la cama
constexpr unsigned long STEP_MS = 50;
constexpr float STEP_ANGLE = 0.02f;  // Una vuelta en unos 16 s
constexpr unsigned long WALK_MIN_MS = 4000, WALK_MAX_MS = 9000, REST_MIN_MS = 1500, REST_MAX_MS = 4000;

static DogView view{nullptr, 0, 0, false};
static float angle = START_ANGLE;
static bool walking = false;
static unsigned long lastStep = 0, modeSince = 0, modeLength = 0;

static void setWalking(bool on, unsigned long now) {
  walking = on;
  modeSince = now;
  modeLength = on ? random(WALK_MIN_MS, WALK_MAX_MS) : random(REST_MIN_MS, REST_MAX_MS);
}

const DogView& dogView() {
  return view;
}

void updateDog(const Pet& p, unsigned long now) {
  if (p.perro != Dog::Out || p.durmiendo) {
    view.art = nullptr;
    return;
  }
  if (!view.art) {
    angle = START_ANGLE;
    setWalking(true, now);
  } else if (now - lastStep < STEP_MS) {
    return;
  }
  lastStep = now;
  if (now - modeSince >= modeLength)
    setWalking(!walking, now);
  if (walking) {
    angle += STEP_ANGLE;
    if (angle >= TWO_PI)
      angle -= TWO_PI;
  }
  const float s = sinf(angle);
  view.x = (int16_t)lroundf(PATH_X + PATH_RADIUS_X * cosf(angle));
  view.feet = (int16_t)lroundf(PATH_FEET + PATH_RADIUS_Y * s);
  view.mirrored = s < 0;  // Por detras va hacia la derecha
  const bool alternate = now / 200 % 2;
  view.art = !alternate ? ART_DOG : walking ? ART_DOG_WALK : ART_DOG_WAG;
}
