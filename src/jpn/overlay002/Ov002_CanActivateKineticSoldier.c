#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

enum { TYPE_WARRIOR = 15 };

/* The card is in this battle, on either side, and fights a Warrior. */
int Ov002_CanActivateKineticSoldier(Ov002Effect *effect) {
    if (BATTLE.player == effect->player && BATTLE.slot == effect->slot) {
        return Ov002_GetSlotType(BATTLE.other, BATTLE.otherSlot) == TYPE_WARRIOR;
    }
    if (BATTLE.other == effect->player && BATTLE.otherSlot == effect->slot) {
        return Ov002_GetSlotType(BATTLE.player, BATTLE.slot) == TYPE_WARRIOR;
    }
    return 0;
}
