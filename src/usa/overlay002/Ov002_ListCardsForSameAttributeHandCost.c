#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetAttribute(int id);
extern int Card_IsMonster(int id);
extern int Ov002_CardHasAttribute(int, int);
extern int Ov002_GoesToGrave(int);

void Ov002_ListCardsForSameAttributeHandCost(int player, int effectId, int filter) {
    int id = DUEL.players[player & 1].hand[filter].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Ov002_CardHasAttribute(id, Card_GetAttribute(effectId)) == 0) {
        return;
    }
    if (Ov002_GoesToGrave(DUEL.players[player & 1].hand[filter].index * 2 + DUEL.players[player &
            1].hand[filter].player) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, filter);
}
