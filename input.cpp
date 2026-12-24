#include "input.h"
#include "config.h"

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
// c ensucia, e llena la energia m da 100 monedas y x pone enfermo al bebe.
void updateSerialCommands(Pet& p) {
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
    case 'm': p.monedas = min(p.monedas + 100, (int)COINS_MAX); break;
    case 'x':
      enfermar(p);
      if (!p.enferma) {
        Serial.println("Solo enferma el bebe: envia antes b");
        return;
      }
      if (p.durmiendo)
        Serial.println("Esta dormida: se vera enferma al despertar");
      break;
    default: return;
  }
  Serial.println("Prueba: cambio aplicado");
}

Buttons readButtons(unsigned long now) {
  Buttons b{};
  b.bootPressed = pressed(bBoot, now);
  b.plusPressed = pressed(bPlus, now);
  b.pwrPressed = pressed(bPwr, now);
  b.bootHeld = bBoot.prev == LOW;
  b.plusHeld = bPlus.prev == LOW;
  return b;
}
