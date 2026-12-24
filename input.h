#pragma once
#include <Arduino.h>
#include "pet.h"

struct Buttons {
  bool bootPressed, plusPressed, pwrPressed;  // Acaba de pulsarse
  bool bootHeld, plusHeld;                    // Sigue pulsado
};

void initInput();
Buttons readButtons(unsigned long);
// Ordenes de prueba desde el monitor serie.
void updateSerialCommands(Pet&);
