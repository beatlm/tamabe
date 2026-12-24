#pragma once
#include <Arduino.h>

enum class LifeStage : uint8_t { Baby, Young, Adult };
// Lo que ha ocurrido por si solo en un ciclo, sin que nadie pulse nada.
enum class PetEvent : uint8_t { None, FellAsleep, WokeUp, Grew, Dirty, Sick };
// Perro salchicha: sin comprar, guardado o en la habitacion.
enum class Dog : uint8_t { None, Hidden, Out };
enum class PetMood : uint8_t { Normal, Happy, Hungry, Sad, Tired, Sick, Sleeping };
struct Pet {
  uint8_t saciedad = 100, felicidad = 100, energia = 100;
  bool durmiendo = false;
  bool agotada = false;  // Se durmio sola: despertara sola al recuperarse
  unsigned long edadTicks = 0, ultimoTick = 0;
  uint8_t suciedad = 0;
  bool enferma = false;   // Solo le pasa al bebe
  uint8_t descuido = 0;  // Ciclos seguidos mal atendido; no se guarda
  uint16_t monedas = 0;
  Dog perro = Dog::None;
  PetMood mood = PetMood::Happy;
};

void resetPet(Pet&);
PetEvent updatePet(Pet&, unsigned long);
LifeStage lifeStage(const Pet&);
void updatePetMood(Pet&);
void alimentar(Pet&, int saciedad, int felicidad);
bool pagar(Pet&, uint16_t precio);  // false si no hay monedas suficientes
void alternarSueno(Pet&);
void enfermar(Pet&);  // Sin efecto si ya no es un bebe
void curar(Pet&);
bool limpiar(Pet&);           // false si ya estaba limpia
bool empezarMinijuego(Pet&);  // Gasta energia; false si esta dormida, enferma o cansada
void premiarMinijuego(Pet&, int puntos, int monedas);
