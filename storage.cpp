#include "storage.h"
#include "config.h"
static unsigned long lastSave=0;void initStorage(){}void loadPet(Pet&p){resetPet(p);}void savePet(const Pet&p){(void)p;}void saveIfNeeded(const Pet&p,unsigned long now){if(now-lastSave<AUTOSAVE_MS)return;lastSave=now;savePet(p);}
