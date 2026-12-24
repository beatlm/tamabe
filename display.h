#pragma once
#include <Arduino.h>
#include "pet.h"
#include "animations.h"
void initDisplay();
void updateDisplay(const Pet&, unsigned long);
// Comida que aparece en la animacion Snack: un dibujo de pixel_art.h.
void setSnack(const char* const* icon);
// Redibuja entera la pantalla principal, al volver de un menu o un juego.
void drawHome(const Pet&);

// Lienzo a pantalla completa para menus y juegos: se dibuja en memoria y se envia de una vez.
class Arduino_GFX;
bool beginOverlay();  // false si no hay memoria
Arduino_GFX* overlay();
void flushOverlay();
// Perro salchicha sobre el lienzo; cada punto ocupa cell x cell pixeles.
void drawDogPreview(int x, int y, int cell);
// Mascota pequena sobre el lienzo, con los pies en (x, groundY).
void drawMiniPet(const AnimationFrame&, LifeStage, int x, int groundY);
