#include "motion.h"
#include "config.h"
#include "animations.h"
#include "sound.h"
#include <Wire.h>

// Acelerometro QMI8658 en +-8 g: 4096 unidades por g.
constexpr int COUNTS_PER_G = 4096;
constexpr uint8_t REG_WHO_AM_I = 0x00, REG_CTRL1 = 0x02, REG_CTRL2 = 0x03, REG_CTRL7 = 0x08, REG_ACCEL = 0x35;
constexpr uint8_t WHO_AM_I_VALUE = 0x05;

constexpr unsigned long SAMPLE_MS = 20, SHAKE_WINDOW_MS = 1000, SHAKE_COOLDOWN_MS = 2500;
constexpr uint8_t MAX_ERRORS = 10;  // Fallos seguidos antes de desactivar el sensor

static uint8_t address = 0;  // 0 = sin sensor
static uint8_t errors = 0, hits = 0;
static bool hasPrevious = false, coolingDown = false;
static int16_t previous[3];
static unsigned long lastSample = 0, windowStart = 0, lastShake = 0;

static bool writeReg(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(address);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

static bool readRegs(uint8_t reg, uint8_t* out, uint8_t count) {
  Wire.beginTransmission(address);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0)
    return false;
  if (Wire.requestFrom(address, count) != count)
    return false;
  for (uint8_t i = 0; i < count; i++)
    out[i] = Wire.read();
  return true;
}

void initMotion() {
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);  // Sin efecto si el audio ya lo inicio
  Wire.setClock(400000);
  for (uint8_t candidate : {(uint8_t)0x6B, (uint8_t)0x6A}) {
    address = candidate;
    uint8_t id = 0;
    if (readRegs(REG_WHO_AM_I, &id, 1) && id == WHO_AM_I_VALUE &&
        writeReg(REG_CTRL1, 0x40) &&  // Lectura consecutiva de registros
        writeReg(REG_CTRL2, 0x26) &&  // +-8 g, 125 Hz
        writeReg(REG_CTRL7, 0x01)) {  // Solo acelerometro
      Serial.println("Acelerometro listo");
      return;
    }
  }
  address = 0;
  Serial.println("ERROR: el acelerometro no responde; no detecta si la agitas");
}

// Agitar = varios cambios bruscos seguidos; un golpe suelto no basta.
static bool shaken(unsigned long now) {
  if (!address || now - lastSample < SAMPLE_MS)
    return false;
  lastSample = now;
  uint8_t raw[6];
  if (!readRegs(REG_ACCEL, raw, sizeof(raw))) {
    hasPrevious = false;
    if (++errors >= MAX_ERRORS) {
      address = 0;
      Serial.println("ERROR: acelerometro desactivado por fallos de lectura");
    }
    return false;
  }
  errors = 0;
  int change = 0;
  for (int i = 0; i < 3; i++) {
    const int16_t value = (int16_t)((uint16_t)raw[i * 2 + 1] << 8 | raw[i * 2]);
    if (hasPrevious)
      change += abs((int)value - (int)previous[i]);
    previous[i] = value;
  }
  hasPrevious = true;
  if (coolingDown) {
    if (now - lastShake < SHAKE_COOLDOWN_MS)
      return false;
    coolingDown = false;
    hits = 0;
  }
  if (change < SHAKE_THRESHOLD_MG * COUNTS_PER_G / 1000)
    return false;
  if (hits == 0 || now - windowStart > SHAKE_WINDOW_MS) {
    windowStart = now;
    hits = 0;
  }
  if (++hits < SHAKE_HITS)
    return false;
  hits = 0;
  coolingDown = true;
  lastShake = now;
  return true;
}

void updateMotion(Pet& p, unsigned long now) {
  if (!shaken(now))
    return;
  if (p.durmiendo) {
    alternarSueno(p);
    playAnimation(AnimationId::WakeUp);
    playSound(SoundId::WakeUp);
    Serial.println("Agitada: se despierta");
  } else {
    playAnimation(AnimationId::Dizzy);
    playSound(SoundId::Dizzy);
    Serial.println("Agitada: se marea");
  }
}
