#pragma once
#include "input.h"
#include "pet.h"

// Menu, mensajes y minijuegos. Devuelve true mientras ocupan la pantalla: la mascota queda en pausa.
bool updateMenu(Pet&, const Buttons&, unsigned long);
