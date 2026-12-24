#pragma once

// Paisaje de los minijuegos, por capas. Cada letra es un cuadro de 4x4 pixeles; '.' es transparente.
// Las capas de LAND_COLS columnas se repiten al desplazarse: el borde derecho empalma con el izquierdo.
// c nube, z nube sombra, i colina lejana, j colina cercana, d hierba, x petalo, y centro de flor, l hojas, v hojas sombra.
constexpr int LAND_CELL = 4, LAND_COLS = 80;
constexpr int CLOUD_ROWS = 12, HILL_ROWS = 14, GRASS_ROWS = 11, LEAVES_ROWS = 6, LEAVES_COLS = 60;

static const char* const ART_CLOUDS[CLOUD_ROWS] = {
    "....................................................cccc........................",
    ".........cccc......................................ccccccc......................",
    ".......cccccccc.cc................................cccccccc......................",
    "......ccccccccccccc................................zzzzzz.......................",
    ".....cccccccccccccc.............................................................",
    "......zzzzzzzzzzzz..............................................................",
    "..................................cccc..............................cccc........",
    ".................................ccccccc..........................cccccccc.cc...",
    "................................cccccccc.........................ccccccccccccc..",
    ".................................zzzzzz.........................cccccccccccccc..",
    ".................................................................zzzzzzzzzzzz...",
    "................................................................................"};

static const char* const ART_HILLS[HILL_ROWS] = {
    "................................................................................",
    "...................................................................iiiiii.......",
    ".................................................................iiiiiiiiii.....",
    "..................................iiiii.........................iiiiiiiiiiii....",
    "...................iiiiiiiiiiiiiiiiiiiiiiii...................iiiiiiiiiiiiiiii..",
    "...............iiiiiiiiiiiiiiiiiiiiiiiiiiiiii................iiiiiiiiiiiiiiiiii.",
    "i..........jjjjiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiii...........jjjiiiiiiiiiiiiiiiiiii",
    "iii......jjjjjjjjiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiii......jjjjjjjjiiiiiiiiiiiiiiiii",
    "iiiiiiiijjjjjjjjjjjiiiiiiiiiiiiiiiiiiiiiiiijjjjjjjjjjjjjjjjjjjjjiiiiiiiiiiiiiiii",
    "iiiiiijjjjjjjjjjjjjjjjjjjjjjjjiiiiiiiiiiiijjjjjjjjjjjjjjjjjjjjjjjiiiiiiiiiiiiiii",
    "jiiijjjjjjjjjjjjjjjjjjjjjjjjjjjjiiiiiiiijjjjjjjjjjjjjjjjjjjjjjjjjjjiiiiiijjjjjjj",
    "jjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjiiiiijjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjj",
    "jjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjj",
    "jjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjj"};

static const char* const ART_GRASS[GRASS_ROWS] = {
    "......................................................d.d.......d.dx............",
    ".......d.d.............................................d.........dxyxd.......d.d",
    "d.d.....d.d.d..x....d.d............................................dd.........d.",
    ".d.........d..xyx....d.d.d.......d.d............................................",
    "...............d........d.........d.d.d.......d.d...............................",
    ".....................................d..x......d.d.d.......d.d.......d.d........",
    "..d.d..................................xyx........d.........d.d.d.....d.d.d.....",
    "...d.d.d.......d.d......................d...............x......d.........d......",
    "......d.........d.d.d.......d.d.......d.d..............xyx......................",
    "...................d.........d.d.d.....d.d.d.......d.d..d.......................",
    "................................d.........d.........d..........................."};

// Copa del arbol de Manzanas: las manzanas salen de detras de las hojas
static const char* const ART_LEAVES[LEAVES_ROWS] = {
    "llllllllllllllllllllllllllllllllllllllllllllllllllllllllllll",
    "vllvllllllvllllllvllllllvllllllvllllllvllllllvllllllvllllllv",
    "lllllvllllllllvllllllllvllllllllvllllllllvllllllllvllllllllv",
    "vlllllllvvlllllllvvllllllvvlllllllvvlllllllvlllllllvvlllllll",
    ".vvvllvv..vvllvvv..vvllvv..vvvllvv..vvllvvv.vvvllvv..vvllvvv",
    "....vv......vv.......vv.......vv......vv.......vv......vv..."};
