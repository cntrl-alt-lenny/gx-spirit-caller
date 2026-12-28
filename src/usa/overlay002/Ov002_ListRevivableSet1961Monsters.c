#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int Card_IsInSet1961(int card);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListRevivableSet1961Monsters(int player, int unused1, int unused2) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = gOv002_Duel.players[b0].graveCount;
    if (cnt > idx) {
        Ov002CardWord *row = gOv002_Duel.players[b0].grave;
        Ov002Player *base = &gOv002_Duel.players[b0];
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0 && Card_IsInSet1961(id) != 0 && Ov002_CanSpecialSummonFromGrave(player, player, idx) != 0) {
                Ov002_AddToCardList(player, GRAVE, idx);
            }
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
