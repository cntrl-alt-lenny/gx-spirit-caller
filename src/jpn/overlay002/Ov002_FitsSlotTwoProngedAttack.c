/* Ov002_FitsSlotTwoProngedAttack: idx + card.id guards, require func_ov002_021c1fa4(...,1),
 * then report whether Ov002_CanTargetSlot holds. */
#include "../game/ov002_effect_steps.h"

int Ov002_FitsSlotTwoProngedAttack(Ov002Effect *effect, int player, int idx) {
    Ov002Slot *sr;
    if (idx >= 5)
        return 0;
    sr = &gOv002_Duel.players[player & 1].slots[idx];
    if (sr->card.id == 0)
        return 0;
    if (func_ov002_021c1fa4(effect, player, idx, 1) == 0)
        return 0;
    return Ov002_CanTargetSlot(effect, player, idx) != 0;
}
