#include "game/ov002_areas.h"
#include "game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int func_0202ef38(int card);
extern int func_ov002_021c33e4(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void func_ov002_0225070c(int player, int unused1, int unused2) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = data_ov002_022cf16c.players[b0].graveCount;
    if (cnt > idx) {
        Ov002CardWord *row = data_ov002_022cf16c.players[b0].grave;
        Ov002Player *base = &data_ov002_022cf16c.players[b0];
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0 && func_0202ef38(id) != 0 && func_ov002_021c33e4(player, player, idx) != 0) {
                Ov002_AddToCardList(player, GRAVE, idx);
            }
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
