#include "../game/ov002_effect_steps.h"

/* The details of event 27, as Ov002_QueueSlotDeparture packs them. */
typedef struct {
    u32 copy : 9;
    u32 controller : 1;
    u32 slot : 4;
    u32 : 1;
    u32 countsAsDestroyed : 1;
    u32 : 3;
    u32 destination : 4;
    u32 skipCheck : 1;
    u32 : 8;
} DepartureDetails;

extern int Card_IsToken(int id);
extern int Card_IsMonster(int id);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);

/* A monster on the player's field, not a token, went to the grave and counts as destroyed. */
int Ov002_CanActivateRopeOfSpirit(Ov002Effect *effect, Ov002Effect *context) {
    DepartureDetails *details = (DepartureDetails *)&effect->value;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].deckCount == 0) {
        return 0;
    }
    if (effect->event == 27 && effect->player == details->controller &&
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
