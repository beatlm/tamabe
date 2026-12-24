#pragma once

// Perro salchicha y su cama, a doble tamano. Las letras son los colores de pixel_art.cpp; '.' es transparente.
// El perro mira a la izquierda; al andar a la derecha se dibuja del reves.
constexpr int DOG_COLS = 26, DOG_ROWS = 14;

static const char* const ART_DOG[DOG_ROWS] = {
    "...KKKK...................",
    "..KNNNNKK.................",
    ".KNNNNNDDK..............KK",
    "KNNKNNDDDDK............KNK",
    "KKNNNNDDDDK...........KNK.",
    "KNNNNNDDDDKKKKKKKKKKKKKNK.",
    ".KKMMNDDDDRNNNNNNNNNNNNNK.",
    "...KKKNDDRNNNNNNNNNNNNNNK.",
    "......KKKRNNNNNNNNNNNNNNK.",
    "......KNNRNNNNNNNNNNNNNNK.",
    "......KNMMMMMMMMMMMMMMNNK.",
    ".......KNNKKKKKKKKKKKNNK..",
    ".......KNNK.........KNNK..",
    ".......KKKK.........KKKK.."};

// Mueve la cola
static const char* const ART_DOG_WAG[DOG_ROWS] = {
    "...KKKK...................",
    "..KNNNNKK.................",
    ".KNNNNNDDK............KK..",
    "KNNKNNDDDDK...........KNK.",
    "KKNNNNDDDDK...........KNK.",
    "KNNNNNDDDDKKKKKKKKKKKKKNK.",
    ".KKMMNDDDDRNNNNNNNNNNNNNK.",
    "...KKKNDDRNNNNNNNNNNNNNNK.",
    "......KKKRNNNNNNNNNNNNNNK.",
    "......KNNRNNNNNNNNNNNNNNK.",
    "......KNMMMMMMMMMMMMMMNNK.",
    ".......KNNKKKKKKKKKKKNNK..",
    ".......KNNK.........KNNK..",
    ".......KKKK.........KKKK.."};

// Paso: alterna con ART_DOG
static const char* const ART_DOG_WALK[DOG_ROWS] = {
    "...KKKK...................",
    "..KNNNNKK.................",
    ".KNNNNNDDK..............KK",
    "KNNKNNDDDDK............KNK",
    "KKNNNNDDDDK...........KNK.",
    "KNNNNNDDDDKKKKKKKKKKKKKNK.",
    ".KKMMNDDDDRNNNNNNNNNNNNNK.",
    "...KKKNDDRNNNNNNNNNNNNNNK.",
    "......KKKRNNNNNNNNNNNNNNK.",
    "......KNNRNNNNNNNNNNNNNNK.",
    "......KNMMMMMMMMMMMMMMNNK.",
    ".......KNNKKKKKKKKKKKNNK..",
    "........KNNK.......KNNK...",
    "........KKKK.......KKKK..."};

constexpr int BED_COLS = 28, BED_ROWS = 14;

static const char* const ART_BED[BED_ROWS] = {
    "............................",
    "............................",
    "............................",
    "............................",
    "..KKKKKKKKKKKKKKKKKKKKKKKK..",
    ".KBBBBBBBBBBBBBBBBBBBBBBBBK.",
    "KBBKKKKKKKKKKKKKKKKKKKKKKBBK",
    "KBKCCCCCCCCCCCCCCCCCCCCCCKBK",
    "KBKCCCCCCCCCCCCCCCCCCCCCCKBK",
    "KBBKCCCCCCCCCCCCCCCCCCCCKBBK",
    "KBBBKKKKKKKKKKKKKKKKKKKKBBBK",
    "KBBBBBBBBBBBBBBBBBBBBBBBBBBK",
    ".KBBBBBBBBBBBBBBBBBBBBBBBBK.",
    "..KKKKKKKKKKKKKKKKKKKKKKKK.."};

// Con el perro dormido dentro
static const char* const ART_BED_ASLEEP[BED_ROWS] = {
    "....KKKK....................",
    "...KNNNNKK..................",
    "..KNNNNNDDK.................",
    ".KNKKNNDDDDK................",
    ".KKNNNNDDDDKKKKKKKKKKKKKKK..",
    ".KNNNNNDDDDKKKKKKKKKKKKKKBK.",
    "KBKKMMNDDDDRNNNNNNNNNNNNNKBK",
    "KBKCKKKNDDRNNNNNNNNNNNNNNKBK",
    "KBKCCCCKKKRNNNNNNNNNNNNNNKBK",
    "KBBKCCCCNNRNNNNNNNNNNNNNNKBK",
    "KBBBKKKKKKKKKKKKKKKKKKKKBBBK",
    "KBBBBBBBBBBBBBBBBBBBBBBBBBBK",
    ".KBBBBBBBBBBBBBBBBBBBBBBBBK.",
    "..KKKKKKKKKKKKKKKKKKKKKKKK.."};
