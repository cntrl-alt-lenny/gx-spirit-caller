#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForAgido(int player, int unused, int kind) {
    int i = 0;
    int b0 = player & 1;
    int id;
    Ov002CardWord *row;
    if (data_ov002_022cf08c.players[b0].graveCount <= i) return;
    row = data_ov002_022cf08c.players[b0].grave;
    do {
        id = row->id;
        if (Card_GetType(id) == 17 && func_ov002_021c3304(player, player, i) != 0) {
            if (kind == ((int)Card_GetLevel(id) >= 6 ? 6 : (int)Card_GetLevel(id))) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
        }
        i++;
        row++;
    } while (i < data_ov002_022cf08c.players[b0].graveCount);
}
