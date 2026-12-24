#pragma once
#include <Arduino.h>

// Habitacion de fondo. Cada letra es un cuadro de 4x4 pixeles; el dibujo empieza bajo las barras.
constexpr int ROOM_CELL = 4, ROOM_COLS = 60, ROOM_ROWS = 51;
constexpr int ROOM_Y = 36;  // Alto de la franja de las barras

struct RoomColor {
  char key;
  uint16_t day, night;
};

static const RoomColor ROOM_COLORS[] = {
    {'p', RGB565(200, 230, 232), RGB565(92, 100, 150)},   // Pared
    {'q', RGB565(188, 221, 225), RGB565(85, 92, 141)},    // Pared, raya
    {'m', RGB565(250, 247, 238), RGB565(136, 140, 180)},  // Rodapie
    {'n', RGB565(214, 208, 196), RGB565(108, 112, 154)},  // Sombra de rodapie y ventana
    {'f', RGB565(228, 190, 140), RGB565(112, 92, 118)},   // Suelo
    {'g', RGB565(206, 164, 114), RGB565(96, 78, 106)},    // Suelo, juntas
    {'w', RGB565(255, 252, 244), RGB565(150, 154, 194)},  // Marco de la ventana y fondo del cuadro
    {'s', RGB565(126, 200, 242), RGB565(28, 32, 78)},     // Cielo
    {'u', RGB565(255, 214, 74), RGB565(246, 240, 204)},   // Sol o luna
    {'c', RGB565(255, 255, 255), RGB565(58, 64, 116)},    // Nube
    {'h', RGB565(126, 196, 104), RGB565(38, 66, 84)},     // Colinas
    {'k', RGB565(176, 120, 72), RGB565(92, 70, 94)},      // Marco del cuadro
    {'r', RGB565(240, 122, 142), RGB565(150, 92, 138)},   // Corazon del cuadro
    {'l', RGB565(84, 172, 92), RGB565(52, 98, 98)},       // Hojas
    {'v', RGB565(52, 132, 72), RGB565(38, 76, 84)},       // Hojas, sombra
    {'t', RGB565(222, 122, 78), RGB565(128, 80, 104)},    // Maceta
    {'o', RGB565(186, 94, 58), RGB565(104, 64, 92)},      // Maceta, sombra
    {'a', RGB565(150, 130, 204), RGB565(92, 80, 142)},    // Alfombra, borde
    {'b', RGB565(186, 170, 228), RGB565(112, 100, 162)},  // Alfombra
};
constexpr int ROOM_COLOR_COUNT = sizeof(ROOM_COLORS) / sizeof(ROOM_COLORS[0]);

static const char* const ROOM_ART[ROOM_ROWS] = {
    "qqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqppp",
    "qqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqppp",
    "qqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqppp",
    "qqwwwwwwwwwwwwwwwwqqqpppqqqpppqqqpppqqqpppqqkkkkkkkkkkkkkppp",
    "qqwsssssswwsssssswqqqpppqqqpppqqqpppqqqpppqqkwwwwwwwwwwwkppp",
    "qqwsssssswwssuusswqqqpppqqqpppqqqpppqqqpppqqkwwwrrwrrwwwkppp",
    "qqwsssssswwsuuuuswqqqpppqqqpppqqqpppqqqpppqqkwwrrrrrrrwwkppp",
    "qqwsssccswwsuuuuswqqqpppqqqpppqqqpppqqqpppqqkwwrrrrrrrwwkppp",
    "qqwssccccwwssuusswqqqpppqqqpppqqqpppqqqpppqqkwwwrrrrrwwwkppp",
    "qqwscccccwwsssssswqqqpppqqqpppqqqpppqqqpppqqkwwwwrrrwwwwkppp",
    "qqwwwwwwwwwwwwwwwwqqqpppqqqpppqqqpppqqqpppqqkwwwwwrwwwwwkppp",
    "qqwsssssswwsssssswqqqpppqqqpppqqqpppqqqpppqqkwwwwwwwwwwwkppp",
    "qqwsssssswwsssssswqqqpppqqqpppqqqpppqqqpppqqkwwwwwwwwwwwkppp",
    "qqwssshhhwwsssssswqqqpppqqqpppqqqpppqqqpppqqkkkkkkkkkkkkkppp",
    "qqwsshhhhwwssshhhwqqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqppp",
    "qqwshhhhhwwhhhhhhwqqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqppp",
    "qqwhhhhhhwwhhhhhhwqqqpppqqqpppqqqpppqqqpppqqqpppqqqplpqqlppp",
    "qqwwwwwwwwwwwwwwwwqqqpppqqqpppqqqpppqqqpppqqqpppqlqpllqllppp",
    "qwwwwwwwwwwwwwwwwwwqqpppqqqpppqqqpppqqqpppqqqpppqllplvllqlpp",
    "qnnnnnnnnnnnnnnnnnnqqpppqqqpppqqqpppqqqpppqqqpppqqlvlvlvllpp",
    "qqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqlvvvlqppp",
    "qqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqplvlqqppp",
    "qqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqtttttttppp",
    "qqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqqpppqqtttttttppp",
    "mmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmtttttmmmm",
    "nnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnnntttttnnnn",
    "ffffffffgfffffffffffffffffffgfffffffffffffffffffgfftttttffff",
    "ffffffffgfffffffffffffffffffgfffffffffffffffffffgfffooofffff",
    "ffffffffgffffffffffffaaaaaaaaaaaaaaaaaafffffffffgfffffffffff",
    "ffffffffgffffffaaaaabbbbbbbbbbbbbbbbbbbbaaaaafffgfffffffffff",
    "ggggggggggggaaaabbbbbbbbbbbbbbbbbbbbbbbbbbbbaaaagggggggggggg",
    "ffffffffffaaabbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbaaaffffffffgf",
    "fffffffffaaabbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbaaafffffffgf",
    "fffffffffaaabbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbaaafffffffgf",
    "ffffffffffaaabbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbaaaffffffffgf",
    "ggggggggggggaaaabbbbbbbbbbbbbbbbbbbbbbbbbbbbaaaagggggggggggg",
    "ffffffffgffffffaaaaabbbbbbbbbbbbbbbbbbbbaaaaafffgfffffffffff",
    "ffffffffgffffffffffffaaaaaaaaaaaaaaaaaafffffffffgfffffffffff",
    "ffffffffgfffffffffffffffffffgfffffffffffffffffffgfffffffffff",
    "ffffffffgfffffffffffffffffffgfffffffffffffffffffgfffffffffff",
    "gggggggggggggggggggggggggggggggggggggggggggggggggggggggggggg",
    "ffffffffffffffffffgfffffffffffffffffffgfffffffffffffffffffgf",
    "ffffffffffffffffffgfffffffffffffffffffgfffffffffffffffffffgf",
    "ffffffffffffffffffgfffffffffffffffffffgfffffffffffffffffffgf",
    "ffffffffffffffffffgfffffffffffffffffffgfffffffffffffffffffgf",
    "gggggggggggggggggggggggggggggggggggggggggggggggggggggggggggg",
    "ffffffffgfffffffffffffffffffgfffffffffffffffffffgfffffffffff",
    "ffffffffgfffffffffffffffffffgfffffffffffffffffffgfffffffffff",
    "ffffffffgfffffffffffffffffffgfffffffffffffffffffgfffffffffff",
    "ffffffffgfffffffffffffffffffgfffffffffffffffffffgfffffffffff",
    "gggggggggggggggggggggggggggggggggggggggggggggggggggggggggggg"};
