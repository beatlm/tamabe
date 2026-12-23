#pragma once
#include <Arduino.h>
constexpr uint8_t PIN_LCD_DC=45,PIN_LCD_CS=21,PIN_LCD_SCK=38,PIN_LCD_MOSI=39,PIN_LCD_RST=40,PIN_LCD_BL=46;
constexpr uint8_t PIN_BUTTON_BOOT=0,PIN_BUTTON_PWR=5,PIN_BUTTON_PLUS=4;
// Audio ES8311 y amplificador
constexpr uint8_t PIN_I2S_MCLK=8,PIN_I2S_BCLK=9,PIN_I2S_WS=10,PIN_I2S_DOUT=12,PIN_AUDIO_PA=7,PIN_I2C_SDA=42,PIN_I2C_SCL=41;
constexpr uint8_t SOUND_VOLUME=60; // 0-100; 0 desactiva el sonido
// Sensibilidad al agitar: cambio brusco minimo (milesimas de g) y cuantos hacen falta en 1 s
constexpr int SHAKE_THRESHOLD_MG=500,SHAKE_HITS=6;
constexpr int SCREEN_W=240,SCREEN_H=240,SPRITE_W=128,SPRITE_H=128,SPRITE_X=56,SPRITE_Y=62;
constexpr unsigned long PET_TICK_MS=10000,UI_REFRESH_MS=50,AUTOSAVE_MS=60000,BUTTON_DEBOUNCE_MS=50;
constexpr uint8_t LEVEL_CRITICAL=20,LEVEL_LOW=40,LEVEL_HAPPY=80;
