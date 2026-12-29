#include "../game/ov002_event_detail.h"
#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"
#include "../game/ov002_summon_rules.h"

/* The hand card at index filter, if it is a monster that can be Special Summoned and one of the
 * collected draw events (25) names its copy. */
void Ov002_ListCardsForDestinyHeroDasher(int player, int unusedCard, int filter) {
    unsigned int side = player;
    unsigned int index = filter;
    Ov002Player *owner;
    Ov002CardWord *hand;
    int id;
    unsigned int i;
    u8 *cursor;
    Ov002EventDetail *event;
    unsigned int count;
    int copy;
    int offset;

    offset = (side & 1) * (int)sizeof(Ov002Player);
    owner = (Ov002Player *)(offset + (int)&DUEL);
    hand = owner->hand;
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
            if (((Ov002Chain *)cursor)->events[0] == 0x19 && side == event->draw.player &&
                    copy == event->draw.copy) {
                Ov002_AddToCardList(side, HAND, index);
                break;
            }
            i++;
            cursor++;
            event++;
        } while (i < count);
    }
}
