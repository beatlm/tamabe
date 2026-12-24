#include "storage.h"
#include "config.h"
#include <Preferences.h>

// Formato guardado. Si cambia algun campo, hay que subir SAVE_VERSION.
constexpr uint8_t SAVE_VERSION = 2;
struct SaveData {
  uint8_t version, saciedad, felicidad, energia, durmiendo, agotada, suciedad;
  uint8_t perro;  // Antes de la tienda este byte era 0, que es "sin perro"
  uint32_t edadTicks;
  uint16_t monedas;  // Desde la version 2
  uint8_t enferma;   // Antes era 0, que es "sana"
  uint8_t reservado;
};

constexpr size_t SAVE_V1_SIZE = 12;  // La version 1 acababa en edadTicks
static_assert(sizeof(SaveData) == 16, "SaveData no debe tener relleno");

static const char* SAVE_KEY = "pet";
static Preferences prefs;
static bool ready = false;
static unsigned long lastSave = 0;
static SaveData lastData{};

static SaveData pack(const Pet& p) {
  SaveData d{};
  d.version = SAVE_VERSION;
  d.saciedad = p.saciedad;
  d.felicidad = p.felicidad;
  d.energia = p.energia;
  d.durmiendo = p.durmiendo ? 1 : 0;
  d.agotada = p.agotada ? 1 : 0;
  d.suciedad = p.suciedad;
  d.edadTicks = p.edadTicks;
  d.monedas = p.monedas;
  d.perro = (uint8_t)p.perro;
  d.enferma = p.enferma ? 1 : 0;
  return d;
}

static bool valid(const SaveData& d) {
  return d.version == SAVE_VERSION && d.saciedad <= 100 && d.felicidad <= 100 && d.energia <= 100 &&
         d.durmiendo <= 1 && d.agotada <= 1 && d.suciedad <= DIRT_MAX && d.monedas <= COINS_MAX &&
         d.perro <= (uint8_t)Dog::Out && d.enferma <= 1;
}

void initStorage() {
  ready = prefs.begin("tamabe", false);
  if (!ready)
    Serial.println("ERROR: no se pudo abrir el almacenamiento");
}

// Sin partida guardada, o si no es valida, empieza una mascota nueva.
void loadPet(Pet& p) {
  resetPet(p);
  if (!ready)
    return;
  if (!prefs.isKey(SAVE_KEY)) {
    Serial.println("Sin partida guardada: mascota nueva");
    return;
  }
  SaveData d{};
  const size_t size = prefs.getBytesLength(SAVE_KEY);
  bool ok = (size == sizeof(d) || size == SAVE_V1_SIZE) && prefs.getBytes(SAVE_KEY, &d, sizeof(d)) == size;
  if (ok && size == SAVE_V1_SIZE && d.version == 1)
    d.version = SAVE_VERSION;  // Partida anterior: sin suciedad ni monedas
  else if (size != sizeof(d))
    ok = false;
  if (!ok || !valid(d)) {
    Serial.println("Partida guardada no valida: mascota nueva");
    return;
  }
  p.saciedad = d.saciedad;
  p.felicidad = d.felicidad;
  p.energia = d.energia;
  p.durmiendo = d.durmiendo == 1;
  p.agotada = d.agotada == 1;  // En partidas anteriores este byte era 0
  p.suciedad = d.suciedad;
  p.edadTicks = d.edadTicks;
  p.monedas = d.monedas;
  p.perro = (Dog)d.perro;
  p.enferma = d.enferma == 1;
  updatePetMood(p);
  lastData = d;
  Serial.println("Partida cargada");
}

// Solo escribe si hay cambios, para no desgastar la flash.
void savePet(const Pet& p) {
  if (!ready)
    return;
  SaveData d = pack(p);
  if (memcmp(&d, &lastData, sizeof(d)) == 0)
    return;
  if (prefs.putBytes(SAVE_KEY, &d, sizeof(d)) != sizeof(d)) {
    Serial.println("ERROR: no se pudo guardar la partida");
    return;
  }
  lastData = d;
  Serial.println("Partida guardada");
}

void saveIfNeeded(const Pet& p, unsigned long now) {
  if (now - lastSave < AUTOSAVE_MS)
    return;
  lastSave = now;
  savePet(p);
}
