#pragma once
#include <Arduino.h>
enum class AnimationId : uint8_t {
  Idle,
  Blink,
  Happy,
  Jump,
  Eat,
  Sleep,
  WakeUp,
  Sad,
  Angry,
  Dizzy,
  Love,
  Look,
  Yawn,
  Wink
};
void initAnimations();
void setBaseAnimation(AnimationId);
void playAnimation(AnimationId);
void updateAnimation(unsigned long);
const uint8_t* currentSprite();
// Primer fotograma de una animacion, para dibujarla fuera de la pantalla principal.
const uint8_t* animationSprite(AnimationId);
bool animationFrameChanged();
// Solo acciones: el parpadeo y los gestos espontaneos no cuentan, se pueden interrumpir.
bool actionAnimationActive();
