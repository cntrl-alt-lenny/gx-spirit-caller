#include "game/ov002_effect_steps.h"
#include "game/ov002_target_monster.h"

int Ov002_FitsSlotArmedDragonLV5(Ov002Effect *effect, int player, int slot) {
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    return Ov002_FitsSlotDestroyOpposingUpToAttack(effect, player, slot);
}
