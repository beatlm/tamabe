#pragma once
#include <Arduino.h>
#include "pet.h"
void initDisplay();
void updateDisplay(const Pet&, unsigned long);
void drawPetStatus(const Pet&);
// Redibuja entera la pantalla principal, al volver de un menu o un juego.
void drawHome(const Pet&);

// Lienzo a pantalla completa para menus y juegos: se dibuja en memoria y se envia de una vez.
class Arduino_GFX;
bool beginOverlay();  // false si no hay memoria
Arduino_GFX* overlay();
void flushOverlay();
// Mascota pequena sobre el lienzo, con los pies en (x, groundY).
void drawMiniPet(const uint8_t* sprite, LifeStage, int x, int groundY);
