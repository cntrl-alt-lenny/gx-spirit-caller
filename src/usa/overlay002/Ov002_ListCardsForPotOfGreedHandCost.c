#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_HasSameName(int first, int second);
extern int Ov002_GoesToGrave(int arg0);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForPotOfGreedHandCost(int player, int arg1, int idx) {
    if (Card_HasSameName(data_ov002_022cf08c.players[player & 1].hand[idx].id, 0x12ec) == 0) return;
    if (Ov002_GoesToGrave(data_ov002_022cf08c.players[player & 1].hand[idx].index * 2 + data_ov002_022cf08c.players[player & 1].hand[idx].player) == 0) return;
    Ov002_AddToCardList(player, HAND, idx);
}
