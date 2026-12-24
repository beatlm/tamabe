#pragma once
#include <Arduino.h>

// Pantalla
constexpr uint8_t PIN_LCD_DC = 45;
constexpr uint8_t PIN_LCD_CS = 21;
constexpr uint8_t PIN_LCD_SCK = 38;
constexpr uint8_t PIN_LCD_MOSI = 39;
constexpr uint8_t PIN_LCD_RST = 40;
constexpr uint8_t PIN_LCD_BL = 46;

// Botones
constexpr uint8_t PIN_BUTTON_BOOT = 0;
constexpr uint8_t PIN_BUTTON_PWR = 5;
constexpr uint8_t PIN_BUTTON_PLUS = 4;

// Audio ES8311 y amplificador
constexpr uint8_t PIN_I2S_MCLK = 8;
constexpr uint8_t PIN_I2S_BCLK = 9;
constexpr uint8_t PIN_I2S_WS = 10;
constexpr uint8_t PIN_I2S_DOUT = 12;
constexpr uint8_t PIN_AUDIO_PA = 7;
constexpr uint8_t PIN_I2C_SDA = 42;
constexpr uint8_t PIN_I2C_SCL = 41;
constexpr uint8_t SOUND_VOLUME = 65;  // 0-100; 0 desactiva el sonido

// Sensibilidad al agitar: cambio brusco minimo (milesimas de g) y cuantos hacen falta en 1 s
constexpr int SHAKE_THRESHOLD_MG = 500;
constexpr int SHAKE_HITS = 6;

// Geometria
constexpr int SCREEN_W = 240;
constexpr int SCREEN_H = 240;
constexpr int SPRITE_W = 128;
constexpr int SPRITE_H = 128;
constexpr int SPRITE_X = 56;
constexpr int SPRITE_Y = 62;

// Tiempos
constexpr unsigned long PET_TICK_MS = 10000;
constexpr unsigned long UI_REFRESH_MS = 50;
constexpr unsigned long AUTOSAVE_MS = 60000;
constexpr unsigned long BUTTON_DEBOUNCE_MS = 50;

// Edad, en ciclos de PET_TICK_MS, a la que pasa a joven (15 min) y a adulta (1 h)
constexpr unsigned long STAGE_YOUNG_TICKS = 90;
constexpr unsigned long STAGE_ADULT_TICKS = 360;

// Suciedad: aparece una cada DIRT_TICKS ciclos despierta (5 min), hasta DIRT_MAX
constexpr unsigned long DIRT_TICKS = 30;
constexpr uint8_t DIRT_MAX = 3;

// Enfermedad del bebe: ciclos seguidos despierto con suciedad o hambre critica (3 min)
constexpr uint8_t SICK_TICKS = 18;

// Minijuegos
constexpr uint8_t GAME_ENERGY = 1;
constexpr uint16_t COINS_MAX = 9999;

// Umbrales de las necesidades
constexpr uint8_t LEVEL_CRITICAL = 20;
constexpr uint8_t LEVEL_LOW = 40;
constexpr uint8_t LEVEL_HAPPY = 80;
