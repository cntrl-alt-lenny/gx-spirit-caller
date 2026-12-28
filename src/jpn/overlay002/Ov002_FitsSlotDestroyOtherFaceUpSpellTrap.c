#include "../game/ov002_effect_steps.h"

extern int Ov002_IsTrapMonster(int player, int slot);

int Ov002_FitsSlotDestroyOtherFaceUpSpellTrap(Ov002Effect *effect, int player, int slot) {
    char *base;

    if (slot < MONSTER_SLOTS) {
        if (Ov002_IsTrapMonster(player, slot) == 0) {
            return 0;
        }
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    if ((COPY(SLOT(player, slot).card)) == effect->copy) {
        return 0;
    }
    return Ov002_CanEffectDestroySlot(effect, player, slot, 0) != 0;
}
