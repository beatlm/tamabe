#pragma once
#include <Arduino.h>
#include "pet.h"
void initDisplay();
void updateDisplay(const Pet&, unsigned long);
void drawPetStatus(const Pet&);
