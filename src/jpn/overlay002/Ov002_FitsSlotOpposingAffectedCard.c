#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_slot.h"

int Ov002_FitsSlotOpposingAffectedCard(Ov002Effect *effect, int player, int slot) {
    Ov002Slot *sr;

    if (player == effect->player) {
        return 0;
    }
    sr = &SLOT(player, slot);
    if (sr->card.id == 0) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
