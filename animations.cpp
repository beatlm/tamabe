#include "animations.h"
#include "baby_art.h"
#include "sprites/sprites.h"

struct AnimationDef {
  AnimationFrame frames[4];
  uint8_t count;
  unsigned long ms;
  bool loop;
};

static const AnimationDef A_IDLE = {
    {{idle_01, &BABY_IDLE_01}, {idle_02, &BABY_IDLE_02}, {idle_03, &BABY_IDLE_03}}, 3, 500, true};
static const AnimationDef A_BLINK = {{{blink, &BABY_BLINK}}, 1, 150, false};
static const AnimationDef A_HAPPY = {{{happy_01, &BABY_HAPPY_01}, {happy_02, &BABY_HAPPY_02}}, 2, 250, true};
static const AnimationDef A_JUMP = {{{jump_01, &BABY_JUMP_01}, {jump_02, &BABY_JUMP_02}}, 2, 220, false};
static const AnimationDef A_EAT = {
    {{eat_01, &BABY_EAT_01}, {eat_02, &BABY_EAT_02}, {eat_03, &BABY_EAT_03}, {eat_04, &BABY_EAT_04}},
    4,
    260,
    false};
static const AnimationDef A_SNACK = {{{idle_01, &BABY_IDLE_01, Bite::Beside},
                                      {happy_02, &BABY_HAPPY_02, Bite::Whole},
                                      {happy_02, &BABY_HAPPY_02, Bite::Bitten},
                                      {eat_04, &BABY_EAT_04, Bite::None}},
                                     4,
                                     350,
                                     false};
static const AnimationDef A_SLEEP = {
    {{sleep_01, &BABY_SLEEP_01}, {sleep_02, &BABY_SLEEP_02}, {sleep_03, &BABY_SLEEP_03}}, 3, 700, true};
static const AnimationDef A_WAKE = {{{wake_up, &BABY_WAKE_UP}}, 1, 450, false};
static const AnimationDef A_SAD = {{{sad, &BABY_SAD}}, 1, 650, true};
static const AnimationDef A_ANGRY = {{{angry, &BABY_ANGRY}}, 1, 600, true};
static const AnimationDef A_DIZZY = {{{dizzy, &BABY_DIZZY}}, 1, 1500, true};
// Solo enferma el bebe; el sprite grande es de reserva
static const AnimationDef A_SICK = {{{dizzy, &BABY_SICK_01}, {dizzy, &BABY_SICK_02}}, 2, 500, true};
static const AnimationDef A_LOVE = {{{love, &BABY_LOVE}}, 1, 500, false};
static const AnimationDef A_LOOK = {
    {{look_left, &BABY_LOOK_LEFT}, {idle_01, &BABY_IDLE_01}, {look_right, &BABY_LOOK_RIGHT}}, 3, 500, false};
static const AnimationDef A_YAWN = {{{yawn, &BABY_YAWN}}, 1, 900, false};
static const AnimationDef A_WINK = {{{wink, &BABY_WINK}}, 1, 450, false};
static AnimationId baseId = AnimationId::Idle, currentId = AnimationId::Idle;
static const AnimationDef* def = &A_IDLE;
static uint8_t frame = 0;
static unsigned long last = 0, lastBlink = 0;
static bool changed = true, temporary = false;
static bool gesture = false;  // La animacion temporal es espontanea
static unsigned long lastGesture = 0, gestureDelay = 10000;
constexpr unsigned long BLINK_MS = 3500;
constexpr unsigned long GESTURE_MIN_MS = 8000, GESTURE_MAX_MS = 15000;
static const AnimationDef* get(AnimationId id) {
  switch (id) {
    case AnimationId::Blink: return &A_BLINK;
    case AnimationId::Happy: return &A_HAPPY;
    case AnimationId::Jump: return &A_JUMP;
    case AnimationId::Eat: return &A_EAT;
    case AnimationId::Snack: return &A_SNACK;
    case AnimationId::Sleep: return &A_SLEEP;
    case AnimationId::WakeUp: return &A_WAKE;
    case AnimationId::Sad: return &A_SAD;
    case AnimationId::Angry: return &A_ANGRY;
    case AnimationId::Dizzy: return &A_DIZZY;
    case AnimationId::Sick: return &A_SICK;
    case AnimationId::Love: return &A_LOVE;
    case AnimationId::Look: return &A_LOOK;
    case AnimationId::Yawn: return &A_YAWN;
    case AnimationId::Wink: return &A_WINK;
    default: return &A_IDLE;
  }
}

static void start(AnimationId id, bool temp) {
  currentId = id;
  def = get(id);
  frame = 0;
  last = millis();
  temporary = temp;
  gesture = false;
  changed = true;
}

static void startGesture(AnimationId id) {
  start(id, true);
  gesture = true;
}

// Normal: mira alrededor o bosteza. Feliz: guina un ojo o da un saltito.
static AnimationId randomGesture() {
  if (baseId == AnimationId::Happy)
    return random(3) ? AnimationId::Wink : AnimationId::Jump;
  return random(3) ? AnimationId::Look : AnimationId::Yawn;
}

void initAnimations() {
  baseId = AnimationId::Idle;
  lastBlink = lastGesture = millis();
  start(baseId, false);
}

void setBaseAnimation(AnimationId id) {
  const bool baseChanged = id != baseId;
  baseId = id;
  // Un gesto se corta si cambia el animo; una accion siempre termina.
  if (gesture ? baseChanged : !temporary && currentId != id)
    start(id, false);
}

void playAnimation(AnimationId id) {
  start(id, true);
  lastGesture = last;
}

void updateAnimation(unsigned long now) {
  const bool resting = currentId == AnimationId::Idle || currentId == AnimationId::Happy;
  if (!temporary && resting && (long)(now - lastGesture) >= (long)gestureDelay) {
    lastGesture = now;
    gestureDelay = random(GESTURE_MIN_MS, GESTURE_MAX_MS);
    startGesture(randomGesture());
    return;
  }
  if (!temporary && currentId == AnimationId::Idle && now - lastBlink >= BLINK_MS) {
    lastBlink = now;
    startGesture(AnimationId::Blink);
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

AnimationFrame animationFrame(AnimationId id) {
  return get(id)->frames[0];
}

AnimationFrame currentFrame() {
  return def->frames[frame];
}

bool animationFrameChanged() {
  bool r = changed;
  changed = false;
  return r;
}

bool actionAnimationActive() {
  return temporary && !gesture;
}
