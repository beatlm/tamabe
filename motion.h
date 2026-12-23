#pragma once
#include <Arduino.h>
#include "pet.h"

void initMotion();
// Al agitarla se marea; si estaba dormida, se despierta.
void updateMotion(Pet&, unsigned long);
