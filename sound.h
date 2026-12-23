#pragma once
#include <Arduino.h>
#include "pet.h"

enum class SoundId : uint8_t { Eat, Play, Refuse, Love, Sleep, WakeUp, Alert, Dizzy, Menu, Clean, Dirty, Coin, Hit };

void initSound();
// Pide un sonido y vuelve al instante; si hay otro sonando, lo sustituye.
void playSound(SoundId);
// Avisa una vez cuando la mascota pasa a estar cansada, hambrienta o triste.
void updateSoundAlerts(const Pet&);
