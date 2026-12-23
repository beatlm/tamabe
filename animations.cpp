#include "animations.h"
#include "sprites/sprites.h"

struct AnimationDef {
  const uint8_t* frames[4];
  uint8_t count;
  unsigned long ms;
  bool loop;
};

static const AnimationDef A_IDLE = {{idle_01, idle_02, idle_03}, 3, 500, true};
static const AnimationDef A_BLINK = {{blink}, 1, 150, false};
static const AnimationDef A_HAPPY = {{happy_01, happy_02}, 2, 250, true};
static const AnimationDef A_JUMP = {{jump_01, jump_02}, 2, 220, false};
static const AnimationDef A_EAT = {{eat_01, eat_02, eat_03, eat_04}, 4, 260, false};
static const AnimationDef A_SLEEP = {{sleep_01, sleep_02, sleep_03}, 3, 700, true};
static const AnimationDef A_WAKE = {{wake_up}, 1, 450, false};
static const AnimationDef A_SAD = {{sad}, 1, 650, true};
static const AnimationDef A_ANGRY = {{angry}, 1, 600, true};
static const AnimationDef A_DIZZY = {{dizzy}, 1, 1500, true};
static const AnimationDef A_LOVE = {{love}, 1, 500, false};
static AnimationId baseId = AnimationId::Idle, currentId = AnimationId::Idle;
static const AnimationDef* def = &A_IDLE;
static uint8_t frame = 0;
static unsigned long last = 0, lastBlink = 0;
static bool changed = true, temporary = false;
constexpr unsigned long BLINK_MS = 3500;
static const AnimationDef* get(AnimationId id) {
  switch (id) {
    case AnimationId::Blink: return &A_BLINK;
    case AnimationId::Happy: return &A_HAPPY;
    case AnimationId::Jump: return &A_JUMP;
    case AnimationId::Eat: return &A_EAT;
    case AnimationId::Sleep: return &A_SLEEP;
    case AnimationId::WakeUp: return &A_WAKE;
    case AnimationId::Sad: return &A_SAD;
    case AnimationId::Angry: return &A_ANGRY;
    case AnimationId::Dizzy: return &A_DIZZY;
    case AnimationId::Love: return &A_LOVE;
    default: return &A_IDLE;
  }
}

static void start(AnimationId id, bool temp) {
  currentId = id;
  def = get(id);
  frame = 0;
  last = millis();
  temporary = temp;
  changed = true;
}

void initAnimations() {
  baseId = AnimationId::Idle;
  lastBlink = millis();
  start(baseId, false);
}

void setBaseAnimation(AnimationId id) {
  baseId = id;
  if (!temporary && currentId != id)
    start(id, false);
}

void playAnimation(AnimationId id) {
  start(id, true);
}

void updateAnimation(unsigned long now) {
  if (!temporary && currentId == AnimationId::Idle && now - lastBlink >= BLINK_MS) {
    lastBlink = now;
    start(AnimationId::Blink, true);
    return;
  }
  if ((long)(now - last) < (long)def->ms)
    return;
  last = now;
  if (frame + 1 < def->count) {
    frame++;
    changed = true;
    return;
  }
  if (temporary) {
    start(baseId, false);
    return;
  }
  if (def->loop && def->count > 1) {
    frame = 0;
    changed = true;
  }
}

const uint8_t* currentSprite() {
  return def->frames[frame];
}

bool animationFrameChanged() {
  bool r = changed;
  changed = false;
  return r;
}

bool actionAnimationActive() {
  return temporary;
}
