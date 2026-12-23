#pragma once
#include <Arduino.h>

enum class LifeStage : uint8_t { Baby, Young, Adult };
// Lo que ha ocurrido por si solo en un ciclo, sin que nadie pulse nada.
enum class PetEvent : uint8_t { None, FellAsleep, WokeUp, Grew, Dirty };
enum class PetMood : uint8_t { Normal, Happy, Hungry, Sad, Tired, Sleeping };
struct Pet {
  uint8_t saciedad = 100, felicidad = 100, energia = 100;
  bool durmiendo = false;
  bool agotada = false;  // Se durmio sola: despertara sola al recuperarse
  unsigned long edadTicks = 0, ultimoTick = 0;
  uint8_t suciedad = 0;
  uint16_t monedas = 0;
  PetMood mood = PetMood::Happy;
};

void resetPet(Pet&);
PetEvent updatePet(Pet&, unsigned long);
LifeStage lifeStage(const Pet&);
void updatePetMood(Pet&);
void alimentar(Pet&);
bool jugar(Pet&);
void alternarSueno(Pet&);
bool limpiar(Pet&);           // false si ya estaba limpia
bool empezarMinijuego(Pet&);  // Gasta energia; false si esta dormida o cansada
void premiarMinijuego(Pet&, int puntos, int monedas);
