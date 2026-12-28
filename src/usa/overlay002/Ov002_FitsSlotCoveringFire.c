#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

/* An own face-up monster other than the one that is attacked. */
int Ov002_FitsSlotCoveringFire(Ov002Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (effect->player != player) {
        return 0;
    }
    if (ACTIVE(PLAYER_OFFSET(player), slot) == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    if (BATTLE.other == player && BATTLE.otherSlot == slot) {
        return 0;
    }
    return 1;
}
