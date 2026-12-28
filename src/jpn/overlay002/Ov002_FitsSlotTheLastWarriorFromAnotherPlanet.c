#include "../game/ov002_effect_steps.h"

/* Another monster of the player that can be destroyed. */
int Ov002_FitsSlotTheLastWarriorFromAnotherPlanet(Ov002Effect *effect, int player, int slot) {
    if (player != effect->player) {
        return 0;
    }
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (COPY(SLOT(player, slot).card) == effect->copy) {
        return 0;
    }
    return Ov002_CanEffectDestroySlot(effect, player, slot, 0) != 0;
}
