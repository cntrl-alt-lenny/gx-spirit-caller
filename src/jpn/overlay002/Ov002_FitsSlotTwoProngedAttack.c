/* Ov002_FitsSlotTwoProngedAttack: idx + card.id guards, require Ov002_CanEffectDestroySlot(...,1),
 * then report whether Ov002_CanTargetSlot holds. */
#include "../game/ov002_effect_steps.h"

int Ov002_FitsSlotTwoProngedAttack(Ov002Effect *effect, int player, int idx) {
    Ov002Slot *sr;
    if (idx >= 5) {
        return 0;
    }
    sr = &gOv002_Duel.players[player & 1].slots[idx];
    if (sr->card.id == 0) {
        return 0;
    }
    if (Ov002_CanEffectDestroySlot(effect, player, idx, 1) == 0) {
        return 0;
    }
    return Ov002_CanTargetSlot(effect, player, idx) != 0;
}
