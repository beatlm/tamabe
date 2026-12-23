#pragma once
#include <Arduino.h>
#include "pet.h"

struct Buttons {
  bool bootPressed, plusPressed, pwrPressed;  // Acaba de pulsarse
  bool bootHeld, plusHeld;                    // Sigue pulsado
  bool plusTap;                               // PLUS soltado tras una pulsacion corta
  bool plusLong;                              // PLUS mantenido LONG_PRESS_MS (una sola vez)
};

void initInput();
Buttons readButtons(unsigned long);
// Descarta la pulsacion de PLUS en curso, para que al soltarla no haga nada.
void ignorePlusUntilRelease();
// Acciones de los botones en la pantalla principal.
void updateInput(Pet&, const Buttons&);
