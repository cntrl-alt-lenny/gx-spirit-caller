/* Ov002_FitsSlotArmedDragonLV5: require Ov002_CanTargetSlot, then delegate to
 * Ov002_FitsSlotDestroyOpposingUpToAttack (all three args forwarded). */
#include "../game/ov002_effect_steps.h"

extern int Ov002_FitsSlotDestroyOpposingUpToAttack(Ov002Effect *effect, int player, int idx);
int Ov002_FitsSlotArmedDragonLV5(Ov002Effect *effect, int player, int idx) {
    if (Ov002_CanTargetSlot(effect, player, idx) == 0)
        return 0;
    return Ov002_FitsSlotDestroyOpposingUpToAttack(effect, player, idx);
}
