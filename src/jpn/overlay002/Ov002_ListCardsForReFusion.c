#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsFusion(int id);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForReFusion(int player, int unused1, int unused2) {
    int i;
    i = 0;
    if (data_ov002_022cf08c.players[player & 1].graveCount <= i) return;
    do {
        if (Card_IsFusion(data_ov002_022cf08c.players[player & 1].grave[i].id) != 0 &&
            func_ov002_021c3304(player, player, i) != 0) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
        i++;
    } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
}
