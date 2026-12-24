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

struct BabyPose;
struct AnimationFrame {
  const uint8_t* sprite;  // Joven y adulta
  const BabyPose* baby;
};

void initAnimations();
void setBaseAnimation(AnimationId);
void playAnimation(AnimationId);
void updateAnimation(unsigned long);
AnimationFrame currentFrame();
// Primer fotograma de una animacion, para dibujarla fuera de la pantalla principal.
AnimationFrame animationFrame(AnimationId);
bool animationFrameChanged();
// Solo acciones: el parpadeo y los gestos espontaneos no cuentan, se pueden interrumpir.
bool actionAnimationActive();
