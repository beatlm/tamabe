#include "pet.h"
#include "config.h"

static uint8_t limitar(int v) {
  return v < 0 ? 0 : v > 100 ? 100 : (uint8_t)v;
}

void resetPet(Pet& p) {
  p = Pet{};
  updatePetMood(p);
}

void updatePetMood(Pet& p) {
  if (p.durmiendo) {
    p.mood = PetMood::Sleeping;
    return;
  }
  if (p.energia <= LEVEL_CRITICAL) {
    p.mood = PetMood::Tired;
    return;
  }
  if (p.saciedad <= LEVEL_CRITICAL) {
    p.mood = PetMood::Hungry;
    return;
  }
  if (p.felicidad <= LEVEL_CRITICAL) {
    p.mood = PetMood::Sad;
    return;
  }
  if (p.saciedad >= LEVEL_HAPPY && p.felicidad >= LEVEL_HAPPY && p.energia >= LEVEL_HAPPY) {
    p.mood = PetMood::Happy;
    return;
  }
  p.mood = PetMood::Normal;
}

LifeStage lifeStage(const Pet& p) {
  if (p.edadTicks >= STAGE_ADULT_TICKS)
    return LifeStage::Adult;
  return p.edadTicks >= STAGE_YOUNG_TICKS ? LifeStage::Young : LifeStage::Baby;
}

PetEvent updatePet(Pet& p, unsigned long now) {
  if (now - p.ultimoTick < PET_TICK_MS)
    return PetEvent::None;
  PetEvent event = PetEvent::None;
  const LifeStage before = lifeStage(p);
  p.ultimoTick = now;
  p.edadTicks++;
  if (lifeStage(p) != before)
    event = PetEvent::Grew;
  p.saciedad = limitar(p.saciedad - 1);
  if (p.durmiendo) {
    p.energia = limitar(p.energia + 2);
    if (p.agotada && p.energia >= LEVEL_HAPPY) {
      p.durmiendo = p.agotada = false;
      event = PetEvent::WokeUp;
    }
  } else {
    p.energia = limitar(p.energia - 1);
    if (p.saciedad < 30)
      p.felicidad = limitar(p.felicidad - 1);
    if (p.energia == 0) {
      p.durmiendo = p.agotada = true;
      event = PetEvent::FellAsleep;
    }
  }
  updatePetMood(p);
  return event;
}

void alimentar(Pet& p) {
  p.saciedad = limitar(p.saciedad + 20);
  updatePetMood(p);
}

// Devuelve false si no juega: dormida o con la energia en nivel critico.
bool jugar(Pet& p) {
  if (p.durmiendo || p.energia <= LEVEL_CRITICAL)
    return false;
  p.felicidad = limitar(p.felicidad + 15);
  p.energia = limitar(p.energia - 10);
  updatePetMood(p);
  return true;
}

void alternarSueno(Pet& p) {
  p.durmiendo = !p.durmiendo;
  p.agotada = false;
  updatePetMood(p);
}
