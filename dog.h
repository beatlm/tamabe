#pragma once
#include <Arduino.h>
#include "pet.h"

// Perro salchicha: da vueltas alrededor de la mascota y, si ella duerme, duerme en su cama.
struct DogView {
  const char* const* art;  // nullptr si no hay perro andando
  int16_t x, feet;         // Borde izquierdo y linea de las patas, en pantalla
  bool mirrored;           // Va hacia la derecha
};

void updateDog(const Pet&, unsigned long);
const DogView& dogView();
