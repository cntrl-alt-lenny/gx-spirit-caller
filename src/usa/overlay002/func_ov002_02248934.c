#include "../game/ov002_duel.h"

extern int Card_HasSameName(int a, int b);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void func_ov002_02248934(int player, int unused1, int unused2)
{
    u32 side = player & 1;
    u32 i = 0;
    if (data_ov002_022cf08c.players[side].graveCount > i) {
        Ov002CardWord *row;
        row = data_ov002_022cf08c.players[side].grave;
        do {
            if (Card_HasSameName(row->id, 0x12e5))
                Ov002_AddToCardList(player, 14, i);
            i++;
            row++;
        } while (i < data_ov002_022cf08c.players[side].graveCount);
    }
}
