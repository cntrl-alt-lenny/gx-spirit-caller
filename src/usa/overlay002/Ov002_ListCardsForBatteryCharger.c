#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int Card_IsBatteryman(int card);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForBatteryCharger(int player, int unused1, int unused2) {
    int side = player & 1;
    unsigned int i = 0;
    unsigned int count = gOv002_Duel.players[side].graveCount;
    if (i < count) {
        int id;
        Ov002CardWord *row;
        row = gOv002_Duel.players[side].grave;
        do {
            id = row->id;
            if (Card_IsMonster(id) != 0 &&
                Card_IsBatteryman(id) != 0 &&
                Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
            i++;
            row++;
        } while (i < gOv002_Duel.players[side].graveCount);
    }
}
