#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_monster.h"

/* A monster of the effect's player that is not immune to the effect. */
int Ov002_FitsSlotOwnAffectedMonster(Ov002Effect *effect, int player, int slot) {
    if (effect->player != player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (DUEL.players[player & 1].slots[slot].card.id == 0) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
