#include "../game/ov002_duel.h"

extern int func_ov002_021babc8(int player, int idx, int arg);
extern void func_ov002_021df53c(int player, int idx, int val);
extern int func_ov002_021df848(int player, int val, int a, int b);

int func_ov002_02266f08(int player)
{
    unsigned int i;

    i = data_ov002_022cf08c.scanIndex;
    if (i < 10) {
        do {
            int side = player ^ (i / 5);
            int idx = i % 5 + 5;
            if (func_ov002_021babc8(side, idx, 0x1406) != 0) {
                Ov002CardWord *s = &data_ov002_022cf08c.players[side & 1].slots[idx].card;
                func_ov002_021df53c(side, idx, s->index * 2 + s->player);
                func_ov002_021df848(player, 500, player != side, 0x1406);
                i = data_ov002_022cf08c.scanIndex;
                data_ov002_022cf08c.scanIndex = i + 1;
                return 0;
            }
            i = data_ov002_022cf08c.scanIndex + 1;
            data_ov002_022cf08c.scanIndex = i;
        } while (i < 10);
    }
    return 1;
}
