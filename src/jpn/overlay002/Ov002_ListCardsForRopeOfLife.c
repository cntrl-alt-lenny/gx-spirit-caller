#include "../game/ov002_event_detail.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"

#define EVENTS_OFFSET 0x5dc             /* of Ov002Chain.events */

extern int Card_IsMonster(int id);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);

/* List the revivable monsters that a recorded destruction sent to this player's Graveyard. */
void Ov002_ListCardsForRopeOfLife(int player, int unusedCard, int unusedArg) {
    u32 i = 0;
    u8 *cursor;
    Ov002EventDetail *event;
    char *row;

    if (EFFECTS.eventCount <= i) {
        return;
    }
    row = (char *)&DUEL.players[player & 1];
    /* EFFECTS.events[i], with the offset added at each read as in the original. */
    cursor = (u8 *)&EFFECTS;
    event = gOv002_Chain_EventDetails;
    do {
        if (cursor[EVENTS_OFFSET] == EVENT_DESTROYED && event->departure.unk16 != 0 &&
                event->departure.countsAsDestroyed != 0 && event->departure.destination == GRAVE) {
            int graveIndex = Ov002_FindInGrave(player, event->departure.copy);

            if (graveIndex >= 0 &&
                    Card_IsMonster(((Ov002Player *)row)->grave[graveIndex].id) != 0 &&
                    Ov002_CanSpecialSummonFromGrave(player, player, graveIndex) != 0) {
                Ov002_AddToCardList(player, GRAVE, graveIndex);
            }
        }
        i++;
        cursor++;
        event++;
    } while (i < EFFECTS.eventCount);
}
