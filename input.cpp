#include "input.h"
#include "config.h"
#include "animations.h"
#include "sound.h"

struct Button {
  uint8_t pin;
  bool prev;
  unsigned long changedAt;
};

static Button bBoot{PIN_BUTTON_BOOT, HIGH, 0}, bPwr{PIN_BUTTON_PWR, HIGH, 0}, bPlus{PIN_BUTTON_PLUS, HIGH, 0};
static bool pressed(Button& b, unsigned long now) {
  bool cur = digitalRead(b.pin), hit = false;
  if (cur != b.prev && now - b.changedAt >= BUTTON_DEBOUNCE_MS) {
    b.changedAt = now;
    if (b.prev == HIGH && cur == LOW)
      hit = true;
    b.prev = cur;
  }
  return hit;
}

void initInput() {
  pinMode(PIN_BUTTON_BOOT, INPUT_PULLUP);
  pinMode(PIN_BUTTON_PWR, INPUT_PULLUP);
  pinMode(PIN_BUTTON_PLUS, INPUT_PULLUP);
  bBoot.prev = digitalRead(bBoot.pin);
  bPwr.prev = digitalRead(bPwr.pin);
  bPlus.prev = digitalRead(bPlus.pin);
}

// Ayuda para probar desde el monitor serie: b, j o a cambian la edad a bebe, joven o adulta;
// c ensucia y e llena la energia.
static void updateSerialCommands(Pet& p) {
  if (!Serial.available())
    return;
  switch (Serial.read()) {
    case 'b': p.edadTicks = 0; break;
    case 'j': p.edadTicks = STAGE_YOUNG_TICKS; break;
    case 'a': p.edadTicks = STAGE_ADULT_TICKS; break;
    case 'c':
      if (p.suciedad < DIRT_MAX)
        p.suciedad++;
      break;
    case 'e':
      p.energia = 100;
      updatePetMood(p);
      break;
    default: return;
  }
  Serial.println("Prueba: cambio aplicado");
}

static unsigned long plusSince = 0;
static bool plusHandled = true;  // La pulsacion en curso ya hizo su efecto

Buttons readButtons(unsigned long now) {
  Buttons b{};
  const bool plusWasHeld = bPlus.prev == LOW;
  b.bootPressed = pressed(bBoot, now);
  b.plusPressed = pressed(bPlus, now);
  b.pwrPressed = pressed(bPwr, now);
  b.bootHeld = bBoot.prev == LOW;
  b.plusHeld = bPlus.prev == LOW;
  if (b.plusPressed) {
    plusSince = now;
    plusHandled = false;
  } else if (plusWasHeld && !plusHandled) {
    if (!b.plusHeld)
      b.plusTap = plusHandled = true;
    else if (now - plusSince >= LONG_PRESS_MS)
      b.plusLong = plusHandled = true;
  }
  return b;
}

void ignorePlusUntilRelease() {
  plusHandled = true;
}

void updateInput(Pet& p, const Buttons& b) {
  updateSerialCommands(p);
  if (b.bootPressed && !p.durmiendo) {
    alimentar(p);
    playAnimation(AnimationId::Eat);
    playSound(SoundId::Eat);
    Serial.println("Accion: alimentar");
  }
  if (b.plusTap && !p.durmiendo) {
    bool feliz = p.felicidad == 100;
    if (!jugar(p)) {
      playAnimation(AnimationId::Angry);
      playSound(SoundId::Refuse);
      Serial.println("Sin energia: no quiere jugar");
    } else {
      bool love = !feliz && p.felicidad == 100;
      playAnimation(love ? AnimationId::Love : AnimationId::Jump);
      playSound(love ? SoundId::Love : SoundId::Play);
      Serial.println("Accion: jugar");
    }
  }
  if (b.pwrPressed) {
    bool was = p.durmiendo;
    alternarSueno(p);
    if (was)
      playAnimation(AnimationId::WakeUp);
    playSound(was ? SoundId::WakeUp : SoundId::Sleep);
    Serial.println(was ? "Accion: despertar" : "Accion: dormir");
  }
}
