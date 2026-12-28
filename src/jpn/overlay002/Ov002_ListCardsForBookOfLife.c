#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForBookOfLife(int player, int arg1, int mode) {
    if (mode == 0) {
        unsigned int i = 0;
        Ov002CardWord *p;
        if (gOv002_Duel.players[player & 1].graveCount > i) {
            p = gOv002_Duel.players[player & 1].grave;
            do {
                if (Card_GetType(p->id) == 2 && Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                    Ov002_AddToCardList(player, GRAVE, i);
                }
                i++;
                p++;
            } while (i < gOv002_Duel.players[player & 1].graveCount);
        }
    } else {
        Ov002CardWord *p;
        Ov002Player *s;
        int other = 1 - player;
        unsigned int i = 0;
        if (gOv002_Duel.players[other & 1].graveCount > i) {
            s = &gOv002_Duel.players[other & 1];
            p = s->grave;
            do {
                if (Card_IsMonster(p->id) != 0) {
                    Ov002_AddToCardList(other, GRAVE, i);
                }
                i++;
                p++;
            } while (i < s->graveCount);
        }
    }
}
