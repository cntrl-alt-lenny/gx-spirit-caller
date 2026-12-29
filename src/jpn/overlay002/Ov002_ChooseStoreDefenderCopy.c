#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_choose_targets.h"

int Ov002_ChooseStoreDefenderCopy(Ov002Effect *effect) {
    Ov002_StoreFieldTargetCopy(effect, BATTLE.other, BATTLE.otherSlot);
    return 1;
}
