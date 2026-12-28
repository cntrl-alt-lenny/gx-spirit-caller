#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetType(int id);
extern int Ov002_IsTrapMonster(int player, int slot);

int Ov002_FitsSlotDestroyFaceUpTrap(Ov002Effect *effect, int player, int slot) {
    int id = SLOT(player, slot).card.id;

    if (slot < MONSTER_SLOTS) {
        if (Ov002_IsTrapMonster(player, slot) == 0) {
            return 0;
        }
    }
    if (id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (Card_GetType(id) != CARD_TYPE_TRAP) {
        return 0;
    }
    if ((SLOT(player, slot).flags >> 9) & 1) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    return Ov002_CanEffectDestroySlot(effect, player, slot, 1) != 0;
}
