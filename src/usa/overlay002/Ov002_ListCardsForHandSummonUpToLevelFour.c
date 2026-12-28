#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Ov002_GetHandCardLevel(int side, int copy);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);

void Ov002_ListCardsForHandSummonUpToLevelFour(int player, int unusedEffectId, int filter) {
    int id = DUEL.players[player & 1].hand[filter].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Ov002_GetHandCardLevel(player, DUEL.players[player & 1].hand[filter].index * 2 +
            DUEL.players[player & 1].hand[filter].player) > 4) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, filter);
}
