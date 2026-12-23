#pragma once
#include <Arduino.h>
#include "pet.h"
void initStorage();
void loadPet(Pet&);
void savePet(const Pet&);
void saveIfNeeded(const Pet&, unsigned long);
