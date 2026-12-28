#include "../game/ov002_effect_steps.h"

/* All five of the opponent's back row slots must be filled. Never for event 35. */
int Ov002_CanActivateStraightFlush(Ov002Effect *effect) {
    int i;
    Ov002Slot *slot;

    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        slot = &DUEL.players[(1 - effect->player) & 1].slots[FIRST_BACK_ROW];
        for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++) {
            if (slot->card.id == 0) {
                return 0;
            }
            slot++;
        }
        return 1;
    }
    return 0;
}
