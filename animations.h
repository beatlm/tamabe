#pragma once
#include <Arduino.h>
enum class AnimationId : uint8_t { Idle, Blink, Happy, Jump, Eat, Sleep, WakeUp, Sad, Angry, Dizzy, Love };
void initAnimations();
void setBaseAnimation(AnimationId);
void playAnimation(AnimationId);
void updateAnimation(unsigned long);
const uint8_t* currentSprite();
bool animationFrameChanged();
bool actionAnimationActive();
