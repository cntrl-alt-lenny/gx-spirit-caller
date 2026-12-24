#include "../game/ov002_duel.h"

extern int Card_GetFrame(int unused0);
extern int Card_IsMonster(int x);
extern int func_ov002_021c3304(int player, int side, int index);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void func_ov002_0224b2c8(int player, int unused1, int unused2) {
    int b0 = player & 1;
    unsigned int i = 0;

    Ov002CardWord *row;
    if (data_ov002_022cf08c.players[b0].graveCount <= i) return;
    row = data_ov002_022cf08c.players[b0].grave;
    do {
        int id = row->id;
        if (Card_IsMonster(id) != 0 && Card_GetFrame(id) == 0 && func_ov002_021c3304(player, player, i) != 0) {
            Ov002_AddToCardList(player, 14, i);
        }
        i++;
        row++;
    } while (i < data_ov002_022cf08c.players[b0].graveCount);
}
