#include "game/ov002_effect_steps.h"
#include "game/card_text.h"
#include "game/ov002_activation_summon.h"

extern int Card_IsToken(int id);

/* A monster on the player's field, not a token, went to the grave and counts as destroyed. */
int Ov002_CanActivateRopeOfSpirit(Ov002Effect *effect, Ov002Effect *context) {
    SlotDepartureEvent *details = &effect->departure;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].deckCount == 0) {
        return 0;
    }
    if (effect->event == EVENT_SLOT_DEPARTURE && effect->player == details->controller &&
            details->slot <= LAST_MONSTER_SLOT && details->skipCheck == 0 &&
            details->countsAsDestroyed != 0 && details->destination == GRAVE) {
        int id = DUEL.records[details->copy].id;

        if (Card_IsToken(id) != 0) {
            return 0;
        }
        return Card_IsMonster(id) != 0;
    }
    return 0;
}
