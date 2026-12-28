#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsFusion(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForReFusion(int player, int unused1, int unused2) {
    int i;
    i = 0;
    if (gOv002_Duel.players[player & 1].graveCount <= i) return;
    do {
        if (Card_IsFusion(gOv002_Duel.players[player & 1].grave[i].id) != 0 &&
            Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
        i++;
    } while (i < gOv002_Duel.players[player & 1].graveCount);
}
