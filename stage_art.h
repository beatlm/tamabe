#pragma once
#include <Arduino.h>

// Adornos de joven y adulta; el bebe esta en baby_art.h. Cada caracter es un color de la paleta; '.' es transparente.
constexpr int ART_ROWS_MAX = 13;
struct StageArt {
  uint8_t size;  // Tamano de la mascota: 128 = original
  uint8_t rows;
  const char* art[ART_ROWS_MAX];
};

// Joven: un brote con dos hojas
static const StageArt ART_YOUNG = {106,
                                   10,
                                   {
                                       ".333.........333.",
                                       "37773.......37773",
                                       "3777733...3377773",
                                       ".377777333777773.",
                                       "..3377777777733..",
                                       "....333777333....",
                                       "......37773......",
                                       "......37773......",
                                       "......37773......",
                                       "......37773......",
                                   }};

// Adulta: una corona
static const StageArt ART_ADULT = {128,
                                   13,
                                   {
                                       "..3........3........3..",
                                       ".343......353......343.",
                                       ".3433....36663....3343.",
                                       ".36633...36663...33663.",
                                       ".366633.3666663.336663.",
                                       ".366666336666633666663.",
                                       ".366666666666666666663.",
                                       ".366666666666666666663.",
                                       ".366446666555666644663.",
                                       ".366446666555666644663.",
                                       ".366666666666666666663.",
                                       ".333333333333333333333.",
                                       ".333333333333333333333.",
                                   }};
