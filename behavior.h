#pragma once
#include "pet.h"
void updateBehavior(const Pet&);
// Animacion y sonido de lo que ocurre solo: dormirse, despertarse o crecer.
void handlePetEvent(const Pet&, PetEvent);
