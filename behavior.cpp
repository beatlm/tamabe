#include "behavior.h"
#include "animations.h"
void updateBehavior(const Pet&p){if(actionAnimationActive())return;switch(p.mood){case PetMood::Sleeping:setBaseAnimation(AnimationId::Sleep);break;case PetMood::Tired:case PetMood::Hungry:case PetMood::Sad:setBaseAnimation(AnimationId::Sad);break;case PetMood::Happy:setBaseAnimation(AnimationId::Happy);break;default:setBaseAnimation(AnimationId::Idle);break;}}
