#pragma once
#include <Arduino.h>
enum class AnimationId : uint8_t {
  Idle,
  Blink,
  Happy,
  Jump,
  Eat,
  Snack,  // Comer algo de la tienda: la comida la pinta display
  Sleep,
  WakeUp,
  Sad,
  Angry,
  Dizzy,
  Sick,
  Love,
  Look,
  Yawn,
  Wink
};

struct BabyPose;
enum class Bite : uint8_t { None, Beside, Whole, Bitten };
struct AnimationFrame {
  const uint8_t* sprite;  // Joven y adulta
  const BabyPose* baby;
  Bite bite;  // Donde va la comida de la tienda; None en las demas animaciones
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
