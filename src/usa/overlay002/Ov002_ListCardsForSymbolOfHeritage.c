#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_HasSameName(int first, int second);
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForSymbolOfHeritage(int a, int unused1, int unused2) {
    int player = a & 1;
    u32 i = 0;
    u32 j;
    int id;
    u32 count;
    Ov002CardWord *p;
    Ov002Player *base;
    Ov002CardWord *q;
    Ov002CardWord *start;
    if (i < gOv002_Duel.players[player].graveCount) {
        base = &gOv002_Duel.players[(u32)player];
        p = base->grave;
        start = p;
        do {
            id = p->id;
            if (Card_IsMonster(id) != 0) {
                count = 0;
                j = 0;

                if (j < base->graveCount) {
                    q = start;
                    do {
                        if (Card_IsMonster(id) != 0) {
                            if (Card_HasSameName(id, q->id) != 0)
                                count++;
                        }
                        j++;
                        q++;
                    } while (j < base->graveCount);
                }
                if (count == 3) {
                    if (Ov002_CanSpecialSummonFromGrave(a, a, i) != 0)
                        Ov002_AddToCardList(a, GRAVE, i);
                }
            }
            i++;
            p++;
        } while (i < base->graveCount);
    }
}
