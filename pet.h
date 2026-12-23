#pragma once
#include <Arduino.h>

enum class LifeStage : uint8_t { Baby, Young, Adult };
// Lo que ha ocurrido por si solo en un ciclo, sin que nadie pulse nada.
enum class PetEvent : uint8_t { None, FellAsleep, WokeUp, Grew };
enum class PetMood : uint8_t { Normal, Happy, Hungry, Sad, Tired, Sleeping };
struct Pet {
  uint8_t saciedad = 100, felicidad = 100, energia = 100;
  bool durmiendo = false;
  bool agotada = false;  // Se durmio sola: despertara sola al recuperarse
  unsigned long edadTicks = 0, ultimoTick = 0;
  PetMood mood = PetMood::Happy;
};

void resetPet(Pet&);
PetEvent updatePet(Pet&, unsigned long);
LifeStage lifeStage(const Pet&);
void updatePetMood(Pet&);
void alimentar(Pet&);
bool jugar(Pet&);
void alternarSueno(Pet&);
