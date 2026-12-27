#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int func_ov002_021c37e4(int side, int copy);
extern int func_ov002_021ca360(int, int);

void Ov002_ListCardsForHandSummonUpToLevelFour(int player, int unusedEffectId, int filter) {
    int id = DUEL.players[player & 1].hand[filter].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (func_ov002_021c37e4(player, DUEL.players[player & 1].hand[filter].index * 2 +
            DUEL.players[player & 1].hand[filter].player) > 4) {
        return;
    }
    if (func_ov002_021ca360(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, filter);
}
