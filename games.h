#pragma once
#include "input.h"
#include "pet.h"

enum class GameId : uint8_t { Apples, Coins };

void startGame(GameId, unsigned long);
// Avanza y dibuja la partida. Devuelve true cuando termina.
bool updateGame(const Buttons&, LifeStage, unsigned long);
// Manzanas o monedas conseguidas en la ultima partida.
int gameScore();
