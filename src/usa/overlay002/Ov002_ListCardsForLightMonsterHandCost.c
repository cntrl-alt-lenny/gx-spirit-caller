#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Card_IsMonster(int id);
extern int Ov002_CardHasAttribute(int a, int b);
extern int Ov002_GoesToGrave(int copy);

void Ov002_ListCardsForLightMonsterHandCost(int player, int unusedCard, int handIndex) {
    int offset = (player & 1) * (int)sizeof(Ov002Player);
    Ov002CardWord *hand = ((Ov002Player *)(offset + (int)&DUEL))->hand;
    unsigned int id = hand[handIndex].id;

    if (Card_IsMonster(id) != 0) {
        if (Ov002_CardHasAttribute(id, ATTR_LIGHT) != 0) {
            if (Ov002_GoesToGrave(COPY(hand[handIndex])) != 0) {
                Ov002_AddToCardList(player, HAND, handIndex);
            }
        }
    }
}
