#include "../game/ov002_effect_steps.h"

/* The details of event 25, as Ov002_QueueDrawCards records them. */
typedef struct {
    u32 copy : 9;
    u32 player : 1;
    u32 hasReason : 1;
    u32 : 21;
} DrawEvent;

extern DrawEvent gOv002_Chain_EventDetails[];
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);

/* The hand card at index filter, if it is a monster that can be Special Summoned and one of the
 * collected draw events (25) names its copy. */
void Ov002_ListCardsForDestinyHeroDasher(int player, int unusedCard, int filter) {
    unsigned int side = player;
    unsigned int index = filter;
    Ov002CardWord *hand;
    int id;
    unsigned int i;
    u8 *cursor;
    DrawEvent *event;
    unsigned int count;
    int copy;
    int offset;

    offset = (side & 1) * (int)sizeof(Ov002Player);
    hand = (Ov002CardWord *)(offset + (int)&DUEL);
    hand = (Ov002CardWord *)((char *)hand + 0x120);
    id = hand[index].id;
    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(side, id) == 0) {
        return;
    }
    copy = COPY(hand[index]);
    cursor = (u8 *)&EFFECTS;
    count = EFFECTS.eventCount;
    i = 0;
    if (i < count) {
        event = gOv002_Chain_EventDetails;
        do {
            /* cursor moves a byte at a time, so this reads events[i]. */
            if (((Ov002Chain *)cursor)->events[0] == 0x19 && side == event->player &&
                    copy == event->copy) {
                Ov002_AddToCardList(side, HAND, index);
                break;
            }
            i++;
            cursor++;
            event++;
        } while (i < count);
    }
}
