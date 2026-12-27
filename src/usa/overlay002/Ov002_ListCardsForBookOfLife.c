#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int id);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForBookOfLife(int player, int arg1, int mode) {
    if (mode == 0) {
        unsigned int i = 0;
        Ov002CardWord *p;
        if (data_ov002_022cf08c.players[player & 1].graveCount > i) {
            p = data_ov002_022cf08c.players[player & 1].grave;
            do {
                if (Card_GetType(p->id) == 2 && func_ov002_021c3304(player, player, i) != 0) {
                    Ov002_AddToCardList(player, GRAVE, i);
                }
                i++;
                p++;
            } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
        }
    } else {
        Ov002CardWord *p;
        Ov002Player *s;
        int other = 1 - player;
        unsigned int i = 0;
        if (data_ov002_022cf08c.players[other & 1].graveCount > i) {
            s = &data_ov002_022cf08c.players[other & 1];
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
