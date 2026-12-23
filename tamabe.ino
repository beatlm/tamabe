#include "config.h"
#include "pet.h"
#include "animations.h"
#include "behavior.h"
#include "input.h"
#include "display.h"
#include "storage.h"
#include "sound.h"
#include "motion.h"
#include "menu.h"

Pet pet;
void setup() {
  Serial.begin(115200);
  initDisplay();
  initInput();
  initStorage();
  loadPet(pet);
  initAnimations();
  updateBehavior(pet);
  drawPetStatus(pet);
  initSound();
  initMotion();
}

void loop() {
  unsigned long now = millis();
  const Buttons buttons = readButtons(now);
  if (updateMenu(pet, buttons, now)) {
    saveIfNeeded(pet, now);
    return;
  }
  updateInput(pet, buttons);
  updateMotion(pet, now);
  handlePetEvent(pet, updatePet(pet, now));
  updateAnimation(now);
  updateBehavior(pet);
  updateSoundAlerts(pet);
  updateDisplay(pet, now);
  saveIfNeeded(pet, now);
}
