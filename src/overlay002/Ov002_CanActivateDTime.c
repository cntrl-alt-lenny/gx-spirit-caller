#include "game/ov002_event_detail.h"
#include "game/ov002_battle.h"
#include "game/ov002_effect_steps.h"

#define EVENTS_OFFSET 0x5dc             /* of Ov002Chain.events */

extern unsigned int Card_GetLevel(int id);
extern int Card_IsElementalHero(int id);

/* For event 27: among the player's recorded Elemental HEROes with faceUp set, the card of this
 * effect's details must have the highest level. The Deck must not be empty. */
int Ov002_CanActivateDTime(Ov002Effect *effect) {
    u32 i;
    int id;
    u8 *cursor;
    Ov002EventDetail *event;
    int highestLevel = 0;

    if (effect->event != EVENT_SLOT_DEPARTURE) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].deckCount == 0) {
        return 0;
    }
    /* EFFECTS.events[i], with the offset added at each read as in the original. */
    cursor = (u8 *)&EFFECTS;
    i = 0;
    if (EFFECTS.eventCount > i) {
        event = gOv002_Chain_EventDetails;
        do {
            if (cursor[EVENTS_OFFSET] == 27) {
                id = DUEL.records[event->departure.copy].id;
                if (event->departure.controller == effect->player && event->departure.faceUp &&
                        Card_IsElementalHero(id) && highestLevel <= (int)Card_GetLevel(id)) {
                    highestLevel = Card_GetLevel(id);
                }
            }
            i++;
            cursor++;
            event++;
        } while (i < EFFECTS.eventCount);
    }
    if (highestLevel != 0) {
        if (highestLevel ==
                (int)Card_GetLevel(DUEL.records[effect->departure.copy].id)) {
            return 1;
        }
    }
    return 0;
}
