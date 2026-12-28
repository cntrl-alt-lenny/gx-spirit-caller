#include "../game/ov002_effect_steps.h"

extern int Ov002_IsTrapMonster(int player, int slot);

/* A card on the effect's own side that is not its source and may be destroyed by it. In a monster
 * zone only a Trap Monster counts. */
int Ov002_FitsSlotGryphonsFeatherDuster(Ov002Effect *effect, int player, int slot) {
    if (effect->player != player) {
        return 0;
    }
    if (slot < MONSTER_SLOTS) {
        if (Ov002_IsTrapMonster(player, slot) == 0) {
            return 0;
        }
    }
    if (DUEL.players[player & 1].slots[slot].card.id == 0) {
        return 0;
    }
    if (DUEL.players[player & 1].slots[slot].card.index * 2 +
                    DUEL.players[player & 1].slots[slot].card.player ==
            effect->copy) {
        return 0;
    }
    return Ov002_CanEffectDestroySlot(effect, player, slot, 1) != 0;
}
