#pragma once
#include <Arduino.h>

// Dibujos de 8x8 a doble tamano. R rojo, G verde, L lima, K contorno, O oro, S y T piedra, W blanco,
// B azul, N marron.
static const char* const ART_APPLE[8] = {"....KG..", "...KGG..", ".RRRRRR.", "RRWRRRRR",
                                         "RWRRRRRR", "RRRRRRRR", ".RRRRRR.", "..RR.RR."};
static const char* const ART_WORM[8] = {".KKK....", "KLLLK...", "KLKLK...", "KLLLK.K.",
                                        "KLLLKKLK", ".KLLKLLK", ".KLLLLK.", "..KKKK.."};
static const char* const ART_COIN[8] = {"..KKKK..", ".KOOOOK.", "KOWOOOOK", "KOWOKOOK",
                                        "KOOOKOOK", "KOOOOOOK", ".KOOOOK.", "..KKKK.."};
static const char* const ART_ROCK[8] = {"...KKK..", "..KTTSK.", ".KTSSSK.", ".KTSSSSK",
                                        "KTSSSSSK", "KTSSSSSK", "KSSSSSSK", "KKKKKKKK"};
static const char* const ART_HEART[8] = {".RR..RR.", "RRRRRRRR", "RRRRRRRR", "RRRRRRRR",
                                         ".RRRRRR.", "..RRRR..", "...RR...", "........"};
static const char* const ART_MOON[8] = {"..KKK...", ".KOOK...", "KOOK....", "KOOK....",
                                         "KOOOK..K", ".KOOKKOK", "..KOOOK.", "...KKK.."};
static const char* const ART_SUN[8] = {"O..OO..O", ".O....O.", "..OOOO..", "O.OOOO.O",
                                         "O.OOOO.O", "..OOOO..", ".O....O.", "O..OO..O"};
static const char* const ART_BROOM[8] = {"......NN", ".....NN.", "....NN..", ".OONN...",
                                         "OOOON...", "OOOOO...", "O.OOO...", "..O.O..."};
static const char* const ART_TREE[8] = {"..GGGG..", ".GGRGGG.", "GGGGGGRG", "GRGGGGGG",
                                         ".GGGRGG.", "...NN...", "...NN...", "..NNNN.."};
static const char* const ART_BALL[8] = {"..KKKK..", ".KRRWWK.", "KRRRWWBK", "KRRWWBBK",
                                         "KRWWBBBK", "KWWBBBRK", ".KBBBRK.", "..KKKK.."};

// Pinta un dibujo de 16x16 pixeles en el lienzo de menus y juegos.
void drawArt(const char* const art[8], int x, int y);
