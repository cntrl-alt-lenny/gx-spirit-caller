#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Card_IsMonster(int id);
extern int Ov002_CardHasAttribute(int a, int b);
extern int Ov002_GoesToGrave(int arg0);

/* The hand card at index filter, if it is a LIGHT monster that would go to the Grave. */
void Ov002_ListCardsForLightMonsterHandCost(int player, int unusedCard, int filter) {
    int offset = (player & 1) * (int)sizeof(Ov002Player);
    Ov002CardWord *hand = (Ov002CardWord *)(offset + (int)&DUEL);

    hand = (Ov002CardWord *)((char *)hand + 0x120);
    unsigned int id = hand[filter].id;

    if (Card_IsMonster(id) != 0) {
        if (Ov002_CardHasAttribute(id, ATTR_LIGHT) != 0) {
            if (Ov002_GoesToGrave(COPY(hand[filter])) != 0) {
                Ov002_AddToCardList(player, HAND, filter);
            }
        }
    }
}
