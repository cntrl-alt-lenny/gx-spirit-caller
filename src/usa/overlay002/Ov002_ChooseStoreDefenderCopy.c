#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern void Ov002_StoreFieldTargetCopy(Ov002Effect *self, unsigned int side, unsigned int slot);

int Ov002_ChooseStoreDefenderCopy(Ov002Effect *effect) {
    Ov002_StoreFieldTargetCopy(effect, BATTLE.other, BATTLE.otherSlot);
    return 1;
}
