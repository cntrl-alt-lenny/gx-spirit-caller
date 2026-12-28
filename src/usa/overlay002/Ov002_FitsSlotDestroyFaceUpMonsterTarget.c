#include "../game/ov002_effect_steps.h"

int Ov002_FitsSlotDestroyFaceUpMonsterTarget(Ov002Effect *effect, unsigned player, int slot) {
    Ov002Slot *w;

    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    w = &SLOT(player, slot);
    if (w->card.id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    return Ov002_CanEffectDestroySlot(effect, player, slot, 1) != 0;
}
