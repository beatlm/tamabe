#pragma once
#include <Arduino.h>
#include "pixel_art.h"

// Tienda: precios en monedas. Las comidas se pagan al comerlas; el perro, una sola vez.
struct Food {
  const char* name;
  const char* const* icon;
  uint16_t price;
  uint8_t saciedad, felicidad;  // Lo que suma
};

static const Food FOODS[] = {
    {"Manzana", ART_APPLE, 0, 20, 0},
    {"Galleta", ART_COOKIE, 5, 15, 5},
    {"Pizza", ART_PIZZA, 15, 40, 10},
    {"Tarta", ART_CAKE, 30, 30, 25},
};
constexpr int FOOD_COUNT = sizeof(FOODS) / sizeof(FOODS[0]);

constexpr uint16_t DOG_PRICE = 150;
