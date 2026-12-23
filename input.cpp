#include "input.h"
#include "config.h"
#include "animations.h"
struct Button{uint8_t pin;bool prev;unsigned long changedAt;};static Button bBoot{PIN_BUTTON_BOOT,HIGH,0},bPwr{PIN_BUTTON_PWR,HIGH,0},bPlus{PIN_BUTTON_PLUS,HIGH,0};
static bool pressed(Button&b,unsigned long now){bool cur=digitalRead(b.pin),hit=false;if(cur!=b.prev&&now-b.changedAt>=BUTTON_DEBOUNCE_MS){b.changedAt=now;if(b.prev==HIGH&&cur==LOW)hit=true;b.prev=cur;}return hit;}
void initInput(){pinMode(PIN_BUTTON_BOOT,INPUT_PULLUP);pinMode(PIN_BUTTON_PWR,INPUT_PULLUP);pinMode(PIN_BUTTON_PLUS,INPUT_PULLUP);bBoot.prev=digitalRead(bBoot.pin);bPwr.prev=digitalRead(bPwr.pin);bPlus.prev=digitalRead(bPlus.pin);}
void updateInput(Pet&p,unsigned long now){if(pressed(bBoot,now)&&!p.durmiendo){alimentar(p);playAnimation(AnimationId::Eat);Serial.println("Accion: alimentar");}if(pressed(bPlus,now)&&!p.durmiendo){
    bool feliz=p.felicidad==100;
    if(!jugar(p)){playAnimation(AnimationId::Angry);Serial.println("Sin energia: no quiere jugar");}
    else{playAnimation(!feliz&&p.felicidad==100?AnimationId::Love:AnimationId::Jump);Serial.println("Accion: jugar");}
  }if(pressed(bPwr,now)){bool was=p.durmiendo;alternarSueno(p);if(was)playAnimation(AnimationId::WakeUp);Serial.println(was?"Accion: despertar":"Accion: dormir");}}
