#include "../game/ov002_effect_steps.h"

extern int Card_IsToken(int id);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);

/* An own monster that is no token and does not carry this effect yet. */
int Ov002_FitsSlotMagicalHats(Ov002Effect *effect, int player, int slot) {
    int id = SLOT(player, slot).card.id;

    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    if (player != effect->player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (Card_IsToken(id) != 0) {
        return 0;
    }
    return Ov002_SlotHasEffect(player, slot, effect->id) == 0 ? 1 : 0;
}
