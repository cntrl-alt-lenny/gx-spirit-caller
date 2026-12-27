#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern void Ov002_StoreFieldTargetCopy(int self, int side, int slot);

int Ov002_ChooseStoreDefenderCopy(int effect) {
    Ov002_StoreFieldTargetCopy(effect, BATTLE.other, BATTLE.otherSlot);
    return 1;
}
