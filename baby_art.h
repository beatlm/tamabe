#pragma once
#include <Arduino.h>

// Bebe dibujado por piezas: cuerpo, ojos, boca y complementos. Cada caracter es un punto:
// K negro, Y amarillo, W blanco, R rojo, B azul, L celeste, O naranja, G verde; '.' es transparente.
constexpr int BABY_COLS = 15, BABY_ROWS = 13;

struct BabyPart {
  int8_t x, y;                 // Esquina, en puntos desde la del cuerpo
  const char* art[BABY_ROWS];  // Las filas que no se usan quedan a nullptr
};

struct BabyPose {
  int8_t lift;  // Pixeles por encima del suelo
  const BabyPart* parts[5];
};

// Cuerpo, copiado de sprites/babymuchi.piskel sin la cara
static const BabyPart BABY_BODY = {
    0,
    0,
    {"...KKKKKKKKK...", "..KYYYYYYYYYK..", ".KYYYYYYYYYYYK.", "KYYYYYYYYYYYYYK", "KYYYYYYYYYYYYYK",
     "KYYYYYYYYYYYYYK", "KYYYYYYYYYYYYYK", "KYYYYYYYYYYYYYK", "KYYYYYYYYYYYYYK", "KYYYYYYYYYYYYYK",
     "KYYYYYYYYYYYYYK", ".KYYYYYYYYYYYK.", "..KKKKKKKKKKK.."}};

// Ojos
static const BabyPart EYES_OPEN = {2, 4, {".KK.....KK.", "KWKK...KWKK", "KKKK...KKKK", ".KK.....KK."}};
static const BabyPart EYES_LEFT = {1, 4, {".KK.....KK.", "KWKK...KWKK", "KKKK...KKKK", ".KK.....KK."}};
static const BabyPart EYES_RIGHT = {3, 4, {".KK.....KK.", "KKWK...KKWK", "KKKK...KKKK", ".KK.....KK."}};
static const BabyPart EYES_CLOSED = {2, 5, {".KK.....KK.", "K..K...K..K"}};
static const BabyPart EYES_ASLEEP = {2, 4, {"K..K...K..K", ".KK.....KK."}};
static const BabyPart EYES_WINK = {2, 4, {".KK........", "KWKK....KK.", "KKKK...K..K", ".KK........"}};
static const BabyPart EYES_ANGRY = {2,
                                    2,
                                    {"KK.......KK", "..KK...KK..", "...........", ".KK.....KK.",
                                     "KWKK...KWKK", "KKKK...KKKK", ".KK.....KK."}};
static const BabyPart EYES_DIZZY = {2, 4, {"K..K...K..K", ".KK.....KK.", ".KK.....KK.", "K..K...K..K"}};
static const BabyPart EYES_LOVE = {
    1, 4, {"RR.RR...RR.RR", "RRRRR...RRRRR", ".RRR.....RRR.", "..R.......R.."}};

// Bocas
static const BabyPart MOUTH_SMILE = {5, 9, {"K...K", ".KKK."}};
static const BabyPart MOUTH_SAD = {5, 9, {".KKK.", "K...K"}};
static const BabyPart MOUTH_OPEN = {5, 8, {".KKK.", "KRRRK", ".KKK."}};
static const BabyPart MOUTH_YAWN = {5, 7, {".KKK.", "KRRRK", "KRRRK", ".KKK."}};
static const BabyPart MOUTH_ASLEEP = {6, 7, {"KKK"}};
static const BabyPart MOUTH_CHEW = {5, 9, {".K.K.", "K.K.K"}};

// Complementos
static const BabyPart TEARS = {3, 8, {"B.......B", "B.......B", "B.......B"}};
static const BabyPart APPLE = {9, 7, {"...G..", "..G...", "RRRRRR", "RWRRRR", "RRRRRR", ".RRRR."}};
static const BabyPart APPLE_NEAR = {7, 8, {"...G..", "..G...", "RRRRRR", "RWRRRR", "RRRRRR", ".RRRR."}};
static const BabyPart APPLE_BITTEN = {7, 8, {"...G..", "..G...", "..RRRR", "...RRR", "..RRRR", ".RRRR."}};
static const BabyPart CRUMBS = {4, 11, {"R..R..R"}};
static const BabyPart BLANKET = {
    -1, 10, {"KKKKKKKKKKKKKKKKK", "KLLLLLLLLLLLLLLLK", "KLLLLLLLLLLLLLLLK", "KKKKKKKKKKKKKKKKK"}};
static const BabyPart BLANKET_HIGH = {-1,
                                      9,
                                      {"KKKKKKKKKKKKKKKKK", "KLLLLLLLLLLLLLLLK", "KLLLLLLLLLLLLLLLK",
                                       "KLLLLLLLLLLLLLLLK", "KKKKKKKKKKKKKKKKK"}};
static const BabyPart Z_SMALL = {15, 1, {"LLL", ".L.", "LLL"}};
static const BabyPart Z_BIG = {16, -3, {"LLLL", "..L.", ".L..", "LLLL"}};
static const BabyPart SPARK = {14, -3, {"..O", ".O.", "O.."}};
static const BabyPart SHADOW_LOW = {3, 15, {".LLLLLLL."}};
static const BabyPart SHADOW_HIGH = {4, 17, {".LLLLL."}};

// Enfermo, copiado de sprites/babymuchienfermo.piskel y apoyado en el suelo. Se encoge en el segundo fotograma.
static const BabyPart SICK_BODY_01 = {
    1,
    2,
    {"..KKKKKKKKK..", ".KYYYYYYYYYK.", "KYYYYYYYYYYYK", "KYYYYYYYYYYYK", "KYYYYYYYYYYYK", "KYKKKKYKKKKYK",
     "KYYYYYYYYYYYK", "KYYYYYYYYYYYK", "KYYYYKKKYYYYK", "KYYYYYYYYYYYK", ".KKKKKKKKKKK."}};
static const BabyPart SICK_BODY_02 = {2,
                                      4,
                                      {".KKKKKKKKK.", "KYYYYYYYYYK", "KYYYYYYYYYK", "KYYYYYYYYYK", "KYKKKYKKKYK",
                                       "KYYYYYYYYYK", "KYYYKKKYYYK", "KYYYYYYYYYK", ".KKKKKKKKK."}};
static const BabyPart SICK_MARKS_01 = {14, -3, {".K.", "KKK", ".K.", "...", "K.."}};
static const BabyPart SICK_MARKS_02 = {13, -1, {"..K.", ".KKK", "..K.", "....", "K..."}};

// Posturas, con el mismo nombre que los sprites grandes
static const BabyPose BABY_IDLE_01 = {0, {&BABY_BODY, &EYES_OPEN, &MOUTH_SMILE}};
static const BabyPose BABY_IDLE_02 = {-2, {&BABY_BODY, &EYES_OPEN, &MOUTH_SMILE}};
static const BabyPose BABY_IDLE_03 = {1, {&BABY_BODY, &EYES_OPEN, &MOUTH_SMILE}};
static const BabyPose BABY_BLINK = {0, {&BABY_BODY, &EYES_CLOSED, &MOUTH_SMILE}};
static const BabyPose BABY_HAPPY_01 = {0, {&BABY_BODY, &EYES_OPEN, &MOUTH_OPEN}};
static const BabyPose BABY_HAPPY_02 = {3, {&BABY_BODY, &EYES_CLOSED, &MOUTH_OPEN}};
static const BabyPose BABY_JUMP_01 = {8, {&BABY_BODY, &EYES_OPEN, &MOUTH_SMILE, &SHADOW_LOW}};
static const BabyPose BABY_JUMP_02 = {16, {&BABY_BODY, &EYES_CLOSED, &MOUTH_OPEN, &SHADOW_HIGH}};
static const BabyPose BABY_EAT_01 = {0, {&BABY_BODY, &EYES_OPEN, &MOUTH_SMILE, &APPLE}};
static const BabyPose BABY_EAT_02 = {0, {&BABY_BODY, &EYES_CLOSED, &MOUTH_OPEN, &APPLE_NEAR}};
static const BabyPose BABY_EAT_03 = {0, {&BABY_BODY, &EYES_CLOSED, &MOUTH_OPEN, &APPLE_BITTEN}};
static const BabyPose BABY_EAT_04 = {0, {&BABY_BODY, &EYES_CLOSED, &MOUTH_CHEW, &CRUMBS}};
static const BabyPose BABY_SLEEP_01 = {0, {&BABY_BODY, &EYES_ASLEEP, &MOUTH_ASLEEP, &BLANKET}};
static const BabyPose BABY_SLEEP_02 = {0, {&BABY_BODY, &EYES_ASLEEP, &MOUTH_ASLEEP, &BLANKET_HIGH, &Z_SMALL}};
static const BabyPose BABY_SLEEP_03 = {0, {&BABY_BODY, &EYES_ASLEEP, &MOUTH_ASLEEP, &BLANKET, &Z_BIG}};
static const BabyPose BABY_WAKE_UP = {0, {&BABY_BODY, &EYES_OPEN, &MOUTH_OPEN, &SPARK}};
static const BabyPose BABY_SAD = {0, {&BABY_BODY, &EYES_OPEN, &MOUTH_SAD, &TEARS}};
static const BabyPose BABY_ANGRY = {0, {&BABY_BODY, &EYES_ANGRY, &MOUTH_SAD}};
static const BabyPose BABY_DIZZY = {0, {&BABY_BODY, &EYES_DIZZY, &MOUTH_SMILE}};
static const BabyPose BABY_LOVE = {0, {&BABY_BODY, &EYES_LOVE, &MOUTH_OPEN}};
static const BabyPose BABY_LOOK_LEFT = {0, {&BABY_BODY, &EYES_LEFT, &MOUTH_SMILE}};
static const BabyPose BABY_LOOK_RIGHT = {0, {&BABY_BODY, &EYES_RIGHT, &MOUTH_SMILE}};
static const BabyPose BABY_YAWN = {0, {&BABY_BODY, &EYES_CLOSED, &MOUTH_YAWN}};
static const BabyPose BABY_WINK = {0, {&BABY_BODY, &EYES_WINK, &MOUTH_OPEN}};
static const BabyPose BABY_SICK_01 = {0, {&SICK_BODY_01, &SICK_MARKS_01}};
static const BabyPose BABY_SICK_02 = {0, {&SICK_BODY_02, &SICK_MARKS_02}};
