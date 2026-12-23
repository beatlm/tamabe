#pragma once
#include <Arduino.h>

enum class PetMood : uint8_t { Normal, Happy, Hungry, Sad, Tired, Sleeping };
struct Pet {
  uint8_t saciedad = 100, felicidad = 100, energia = 100;
  bool durmiendo = false;
  unsigned long edadTicks = 0, ultimoTick = 0;
  PetMood mood = PetMood::Happy;
};

void resetPet(Pet&);
void updatePet(Pet&, unsigned long);
void updatePetMood(Pet&);
void alimentar(Pet&);
bool jugar(Pet&);
void alternarSueno(Pet&);
