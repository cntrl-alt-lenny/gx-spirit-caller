#include "game/ov002_areas.h"
#include "game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int func_ov002_021c33e4(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void func_ov002_0224a28c(int player, int unused1, int unused2) {
    unsigned int i = 0;
    Ov002CardWord *row;
    if (data_ov002_022cf16c.players[player & 1].graveCount > i) {
        row = data_ov002_022cf16c.players[player & 1].grave;
        do {
            if (Card_GetType(row->id) == 0xb) {
                if (func_ov002_021c33e4(player, player, i) != 0) {
                    Ov002_AddToCardList(player, GRAVE, i);
                }
            }
            i++;
            row++;
        } while (i < data_ov002_022cf16c.players[player & 1].graveCount);
    }
}
