#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_slot.h"

extern unsigned int Card_GetType(int id);

int Ov002_FitsSlotSpellOrSetDestruction(Ov002Effect *effect, int player, int slot) {
    unsigned int id;

    id = SLOT(player, slot).card.id;
    if (id == 0) {
        return 0;
    }
    if (slot < MONSTER_SLOTS || slot > FIELD_SLOT) {
        return 0;
    }
    if (SLOT(player, slot).faceUp != 0) {
        if (((SLOT(player, slot).flags >> 9) & 1) == 0) {
            if (Card_GetType(id) == CARD_TYPE_TRAP) {
                return 0;
            }
        }
    }
    if (COPY(SLOT(player, slot).card) == effect->copy) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    return Ov002_CanEffectDestroySlot(effect, player, slot, 1) != 0;
}
