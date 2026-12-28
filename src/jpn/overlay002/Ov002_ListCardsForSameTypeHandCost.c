#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int id);
extern int Ov002_GoesToGrave(int copy);

void Ov002_ListCardsForSameTypeHandCost(int player, int sourceCardId, int handIndex) {
    int id = gOv002_Duel.players[player & 1].hand[handIndex].id;
    unsigned int type;
    if (!Card_IsMonster(id)) {
        return;
    }
    type = Card_GetType(id);
    if (type != Card_GetType(sourceCardId)) {
        return;
    }
    if (!Ov002_GoesToGrave(COPY(DUEL.players[player & 1].hand[handIndex]))) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
