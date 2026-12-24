#pragma once
#include <Arduino.h>
#include <Arduino_GFX_Library.h>
#include "sprite_idle_01.h"
#include "sprite_idle_02.h"
#include "sprite_idle_03.h"
#include "sprite_blink.h"
#include "sprite_happy_01.h"
#include "sprite_happy_02.h"
#include "sprite_jump_01.h"
#include "sprite_jump_02.h"
#include "sprite_eat_01.h"
#include "sprite_eat_02.h"
#include "sprite_eat_03.h"
#include "sprite_eat_04.h"
#include "sprite_sleep_01.h"
#include "sprite_sleep_02.h"
#include "sprite_sleep_03.h"
#include "sprite_wake_up.h"
#include "sprite_sad.h"
#include "sprite_angry.h"
#include "sprite_dizzy.h"
#include "sprite_love.h"
#include "sprite_look_left.h"
#include "sprite_look_right.h"
#include "sprite_yawn.h"
#include "sprite_wink.h"
inline uint16_t colorSprite(uint8_t i) {
  switch (i) {
    case 0: return RGB565(255, 255, 255);
    case 1: return RGB565(244, 88, 157);
    case 2: return RGB565(222, 56, 128);
    case 3: return RGB565(25, 18, 33);
    case 4: return RGB565(233, 50, 67);
    case 5: return RGB565(55, 132, 200);
    case 6: return RGB565(248, 174, 36);
    case 7: return RGB565(29, 143, 79);
    case 8: return RGB565(139, 201, 238);
    // Colores del bebe
    case 9: return RGB565(236, 212, 26);
    case 10: return RGB565(251, 250, 244);
    case 11: return RGB565(0, 0, 0);
    // Blanco opaco de ojos y brillos; el 0 deja ver el fondo
    case 12: return RGB565(255, 255, 255);
    default: return RGB565(255, 255, 255);
  }
}
