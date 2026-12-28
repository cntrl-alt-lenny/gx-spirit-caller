#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon.h"

/* A face-down defence monster of the other player that the current events say was just Set or
 * Special Summoned. */
int Ov002_FitsSlotShadowOfEyes(Ov002Effect *effect, int player, int slot) {
    u32 i;

    if (DUEL.players[player & 1].slots[slot].card.id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (DUEL.players[player & 1].slots[slot].faceUp != 0) {
        return 0;
    }
    if (DUEL.players[player & 1].slots[slot].battlePosition == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    for (i = 0; i < EFFECTS.eventCount; i++) {
        if (EFFECTS.events[i] == EVENT_SPECIAL_SUMMON || EFFECTS.events[i] == EVENT_SET_MONSTER) {
            Ov002SummonEvent *summon = (Ov002SummonEvent *)&EFFECTS.details[i];

            if (player == summon->player && slot == summon->slot && !summon->faceUp &&
                    summon->position) {
                return 1;
            }
        }
    }
    return 0;
}
