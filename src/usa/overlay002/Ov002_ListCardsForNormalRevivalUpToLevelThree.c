#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int Card_GetFrame(int id);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForNormalRevivalUpToLevelThree(int side, int unused1, int unused2)
{
    unsigned int i = 0;
    Ov002CardWord *p;
    int k;
    unsigned int id;

    if (!(i < (unsigned int)gOv002_Duel.players[side & 1].graveCount)) {
        return;
    }
    k = 14;
    p = gOv002_Duel.players[side & 1].grave;
    do {
        id = p->id;
        if (Card_IsMonster(id) != 0 && Card_GetFrame(id) == 0 && (int)Card_GetLevel(id) <= 3) {
            if (Ov002_CanSpecialSummonFromGrave(side, side, i) != 0) {
                Ov002_AddToCardList(side, k, i);
            }
        }
        i++;
        p++;
    } while (i < gOv002_Duel.players[side & 1].graveCount);
}
