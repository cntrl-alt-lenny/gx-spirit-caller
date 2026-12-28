#include "../game/ov002_effect_steps.h"

extern int Ov002_IsTrapMonster(int player, int slot);

/* A face-down Spell or Trap, also a Trap in a monster slot, but not the card itself. */
int Ov002_FitsSlotNoblemanOfExtermination(Ov002Effect *effect, int player, int slot) {
    if (slot < MONSTER_SLOTS) {
        if (Ov002_IsTrapMonster(player, slot) == 0) {
            return 0;
        }
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (COPY(SLOT(player, slot).card) == effect->copy) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    if (Ov002_CanEffectDestroySlot(effect, player, slot, 1) == 0) {
        return 0;
    }
    return SLOT(player, slot).faceUp == 0;
}
