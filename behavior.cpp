#include "behavior.h"
#include "animations.h"
#include "sound.h"

void updateBehavior(const Pet& p) {
  if (actionAnimationActive())
    return;
  switch (p.mood) {
    case PetMood::Sleeping: setBaseAnimation(AnimationId::Sleep); break;
    case PetMood::Sick: setBaseAnimation(AnimationId::Sick); break;
    case PetMood::Tired: setBaseAnimation(AnimationId::Dizzy); break;
    case PetMood::Hungry: setBaseAnimation(AnimationId::Angry); break;
    case PetMood::Sad: setBaseAnimation(AnimationId::Sad); break;
    case PetMood::Happy: setBaseAnimation(AnimationId::Happy); break;
    default: setBaseAnimation(AnimationId::Idle); break;
  }
}

void handlePetEvent(const Pet& p, PetEvent event) {
  switch (event) {
    case PetEvent::FellAsleep:
      playSound(SoundId::Sleep);
      Serial.println("Agotada: se duerme sola");
      break;
    case PetEvent::WokeUp:
      playAnimation(AnimationId::WakeUp);
      playSound(SoundId::WakeUp);
      Serial.println("Recuperada: se despierta sola");
      break;
    case PetEvent::Grew:
      Serial.println(lifeStage(p) == LifeStage::Adult ? "Ha crecido: adulta" : "Ha crecido: joven");
      if (p.durmiendo)
        break;  // No la despierta para celebrarlo
      playAnimation(AnimationId::Love);
      playSound(SoundId::Love);
      break;
    case PetEvent::Sick: Serial.println("Ha enfermado: hay que curarla"); break;  // Suena el aviso de animo
    case PetEvent::Dirty:
      playSound(SoundId::Dirty);
      Serial.println("Hay que limpiar");
      break;
    default: break;
  }
}
