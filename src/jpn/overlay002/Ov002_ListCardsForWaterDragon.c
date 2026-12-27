#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_HasSameName(int first, int second);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForWaterDragon(int player, int unused, int code) {
    unsigned int i = 0;
    Ov002CardWord *e;
    if (data_ov002_022cf08c.players[player & 1].graveCount > i) {
        e = data_ov002_022cf08c.players[player & 1].grave;
        do {
            if (Card_HasSameName(e->id, code) != 0 && func_ov002_021c3304(player, player, i) != 0)
                Ov002_AddToCardList(player, GRAVE, i);
            i++;
            e++;
        } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
    }
}
