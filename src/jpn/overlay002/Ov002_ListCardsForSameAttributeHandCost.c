#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetAttribute(int id);
extern int Card_IsMonster(int id);
extern int Ov002_CardHasAttribute(int a, int b);
extern int Ov002_GoesToGrave(int copy);

void Ov002_ListCardsForSameAttributeHandCost(int player, int sourceCardId, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Ov002_CardHasAttribute(id, Card_GetAttribute(sourceCardId)) == 0) {
        return;
    }
    if (Ov002_GoesToGrave(COPY(DUEL.players[player & 1].hand[handIndex])) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
