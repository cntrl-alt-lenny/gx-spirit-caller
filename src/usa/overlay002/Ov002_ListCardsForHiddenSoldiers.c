#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Ov002_CardHasAttribute(int a, int b);
extern int func_ov002_021c37e4(int side, int copy);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForHiddenSoldiers(int player, int unused, int idx) {
    int id = data_ov002_022cf08c.players[player & 1].hand[idx].id;
    if (Ov002_CardHasAttribute(id, 2) == 0)
        return;
    if (func_ov002_021c37e4(player, data_ov002_022cf08c.players[player & 1].hand[idx].index * 2 + data_ov002_022cf08c.players[player & 1].hand[idx].player) > 4)
        return;
    if (func_ov002_021ca360(player, id) == 0)
        return;
    Ov002_AddToCardList(player, HAND, idx);
}
