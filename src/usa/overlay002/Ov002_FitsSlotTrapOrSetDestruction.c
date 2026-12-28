#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetType(int id);
extern int Ov002_IsTrapMonster(int player, int slot);

int Ov002_FitsSlotTrapOrSetDestruction(Ov002Effect *effect, int player, int slot) {
    unsigned int id;

    id = SLOT(player, slot).card.id;
    if (id == 0) {
        return 0;
    }
    if (slot < MONSTER_SLOTS) {
        if (Ov002_IsTrapMonster(player, slot) == 0) {
            return 0;
        }
    }
    if (slot == FIELD_SLOT) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    if (Ov002_CanEffectDestroySlot(effect, player, slot, 1) == 0) {
        return 0;
    }
    if ((SLOT(player, slot).flags >> 9) & 1) {
        return 0;
    }
    if (SLOT(player, slot).faceUp != 0) {
        return Card_GetType(id) == CARD_TYPE_TRAP;
    }
    return 1;
}
