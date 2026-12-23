#include "sound.h"
#include "config.h"
#include "animations.h"
#include <ESP_I2S.h>
#include <Wire.h>

constexpr uint32_t SAMPLE_RATE = 16000;  // MCLK = 256 x 16000 = 4,096 MHz
constexpr uint8_t ES8311_ADDR = 0x18;
constexpr int16_t AMPLITUDE = 6000;  // Margen amplio frente al maximo (32767)
constexpr int CHUNK_FRAMES = 128;    // 8 ms por bloque
constexpr int DMA_CHUNKS = 12;       // Silencio suficiente para vaciar el buffer de I2S

struct Note {
  uint16_t hz, ms;
};  // hz=0: silencio
struct Melody {
  const Note* notes;
  uint8_t count;
};

static const Note N_EAT[] = {{330, 60}, {0, 200}, {392, 60}, {0, 200}, {330, 60}, {0, 200}, {392, 60}};
static const Note N_PLAY[] = {{523, 80}, {659, 80}, {784, 140}};
static const Note N_REFUSE[] = {{220, 140}, {0, 40}, {165, 220}};
static const Note N_LOVE[] = {{659, 90}, {784, 90}, {1047, 220}};
static const Note N_SLEEP[] = {{523, 160}, {392, 160}, {330, 280}};
static const Note N_WAKE[] = {{392, 90}, {523, 90}, {659, 160}};
static const Note N_ALERT[] = {{880, 90}, {0, 70}, {880, 90}};
static const Note N_DIZZY[] = {{587, 90}, {440, 90}, {554, 90}, {415, 90}, {523, 90}, {392, 200}};
static const Note N_MENU[] = {{659, 40}};
static const Note N_CLEAN[] = {{784, 60}, {988, 60}, {1175, 60}, {1568, 140}};
static const Note N_DIRTY[] = {{196, 90}, {165, 90}, {131, 160}};
static const Note N_COIN[] = {{988, 50}, {1319, 90}};
static const Note N_HIT[] = {{196, 70}, {131, 140}};

#define MELODY(n)               \
  Melody {                      \
    n, sizeof(n) / sizeof(n[0]) \
  }
static Melody melodyFor(SoundId id) {
  switch (id) {
    case SoundId::Eat: return MELODY(N_EAT);
    case SoundId::Play: return MELODY(N_PLAY);
    case SoundId::Refuse: return MELODY(N_REFUSE);
    case SoundId::Love: return MELODY(N_LOVE);
    case SoundId::Sleep: return MELODY(N_SLEEP);
    case SoundId::WakeUp: return MELODY(N_WAKE);
    case SoundId::Dizzy: return MELODY(N_DIZZY);
    case SoundId::Menu: return MELODY(N_MENU);
    case SoundId::Clean: return MELODY(N_CLEAN);
    case SoundId::Dirty: return MELODY(N_DIRTY);
    case SoundId::Coin: return MELODY(N_COIN);
    case SoundId::Hit: return MELODY(N_HIT);
    default: return MELODY(N_ALERT);
  }
}

static I2SClass i2s;
static QueueHandle_t queue = nullptr;  // nullptr = sonido desactivado

static bool writeReg(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(ES8311_ADDR);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

// Solo reproduccion: esclavo I2S, 16 bits, 16 kHz, reloj por el pin MCLK.
static bool initCodec() {
  if (!Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL))
    return false;
  if (!writeReg(0x00, 0x1F))
    return false;  // Reinicio
  delay(20);
  const uint8_t volume = (uint8_t)((SOUND_VOLUME > 100 ? 100 : SOUND_VOLUME) * 255 / 100);
  const uint8_t regs[][2] = {
      {0x00, 0x00},  {0x00, 0x80},  // Fin del reinicio y encendido
      {0x01, 0x3F},  {0x02, 0x00},  // Relojes activos, sin divisor previo
      {0x03, 0x10},  {0x04, 0x10}, {0x05, 0x00}, {0x06, 0x03},
      {0x07, 0x00},  {0x08, 0xFF}, {0x09, 0x0C}, {0x0A, 0x0C},  // I2S de 16 bits
      {0x0D, 0x01},  {0x0E, 0x02}, {0x12, 0x00}, {0x13, 0x10},  // Etapa analogica, DAC y salida
      {0x1C, 0x6A},  {0x37, 0x08},                              // Sin ecualizador
      {0x32, volume}};
  for (const auto& r : regs)
    if (!writeReg(r[0], r[1]))
      return false;
  return true;
}

static bool writeSilence(int chunks) {
  static const int16_t zeros[CHUNK_FRAMES * 2] = {};
  while (chunks-- > 0)
    if (i2s.write((const uint8_t*)zeros, sizeof(zeros)) != sizeof(zeros))
      return false;
  return true;
}

// Onda cuadrada que se apaga poco a poco. Devuelve false si llega otro sonido o falla I2S.
static bool playNote(const Note& n) {
  static int16_t buf[CHUNK_FRAMES * 2];
  const int total = (int)(SAMPLE_RATE * n.ms / 1000);
  const int attack = SAMPLE_RATE / 500;  // 2 ms, evita chasquidos
  uint32_t phase = 0;
  const uint32_t step = (uint32_t)(((uint64_t)n.hz << 32) / SAMPLE_RATE);
  for (int done = 0; done < total;) {
    if (uxQueueMessagesWaiting(queue) > 0)
      return false;
    const int frames = min(CHUNK_FRAMES, total - done);
    for (int i = 0; i < frames; i++, done++) {
      int level = 0;
      if (n.hz) {
        level = (int)((int64_t)AMPLITUDE * (total - done) / total);
        if (done < attack)
          level = level * done / attack;
        if (phase & 0x80000000u)
          level = -level;
        phase += step;
      }
      buf[i * 2] = buf[i * 2 + 1] = (int16_t)level;
    }
    const size_t bytes = frames * 2 * sizeof(int16_t);
    if (i2s.write((const uint8_t*)buf, bytes) != bytes)
      return false;
  }
  return true;
}

static void soundTask(void*) {
  SoundId id;
  for (;;) {
    if (xQueueReceive(queue, &id, portMAX_DELAY) != pdTRUE)
      continue;
    digitalWrite(PIN_AUDIO_PA, HIGH);
    writeSilence(3);  // Deja estabilizar el amplificador
    do {
      const Melody m = melodyFor(id);
      for (int i = 0; i < m.count; i++)
        if (!playNote(m.notes[i]))
          break;
    } while (xQueueReceive(queue, &id, 0) == pdTRUE);
    writeSilence(DMA_CHUNKS);
    digitalWrite(PIN_AUDIO_PA, LOW);  // Sin zumbido ni consumo en reposo
  }
}

void initSound() {
  pinMode(PIN_AUDIO_PA, OUTPUT);
  digitalWrite(PIN_AUDIO_PA, LOW);
  if (SOUND_VOLUME == 0)
    return;
  i2s.setPins(PIN_I2S_BCLK, PIN_I2S_WS, PIN_I2S_DOUT, -1, PIN_I2S_MCLK);
  if (!i2s.begin(I2S_MODE_STD, SAMPLE_RATE, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO)) {
    Serial.println("ERROR: no se pudo iniciar I2S; sin sonido");
    return;
  }
  if (!initCodec()) {
    Serial.println("ERROR: el chip de audio no responde; sin sonido");
    i2s.end();
    return;
  }
  queue = xQueueCreate(1, sizeof(SoundId));
  if (!queue || xTaskCreatePinnedToCore(soundTask, "sound", 4096, nullptr, 1, nullptr, 0) != pdPASS) {
    Serial.println("ERROR: no se pudo crear la tarea de sonido");
    if (queue) {
      vQueueDelete(queue);
      queue = nullptr;
    }
    i2s.end();
    return;
  }
  Serial.println("Sonido listo");
}

void playSound(SoundId id) {
  if (queue)
    xQueueOverwrite(queue, &id);
}

void updateSoundAlerts(const Pet& p) {
  static PetMood last = p.mood;  // Al arrancar no avisa
  if (actionAnimationActive() || p.mood == last)
    return;  // Espera a que acabe la accion
  last = p.mood;
  if (last == PetMood::Tired || last == PetMood::Hungry || last == PetMood::Sad)
    playSound(SoundId::Alert);
}
