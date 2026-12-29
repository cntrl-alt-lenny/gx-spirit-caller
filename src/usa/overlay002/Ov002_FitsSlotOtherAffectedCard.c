#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_slot.h"

int Ov002_FitsSlotOtherAffectedCard(Ov002Effect *effect, int player, int slot) {
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (COPY(SLOT(player, slot).card) == effect->copy) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
