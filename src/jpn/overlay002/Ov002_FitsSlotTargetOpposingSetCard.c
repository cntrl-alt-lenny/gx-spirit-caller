#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_slot.h"

int Ov002_FitsSlotTargetOpposingSetCard(Ov002Effect *effect, int player, int slot) {
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (SLOT(player, slot).faceUp != 0) {
        return 0;
    }
    return Ov002_CanTargetSlot(effect, player, slot) != 0;
}
