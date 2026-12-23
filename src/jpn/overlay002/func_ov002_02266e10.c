#include "../game/ov002_duel.h"

extern int func_ov002_021babc8(int player, int idx, int arg);
extern int func_ov002_021c3270(int player);
extern void func_ov002_021df53c(int player, int idx, int val);
extern int func_ov002_021df848(int player, int val, int a, int b);

int func_ov002_02266e10(int player)
{
    unsigned int i;
    int other;

    if (data_ov002_022cf08c.scanIndex == 0) {
        data_ov002_022cf08c.scanIndex = 5;
    }

    i = data_ov002_022cf08c.scanIndex;
    if (i < 10) {
        other = 1 - player;
        do {
            if (func_ov002_021babc8(player, i, 0x1491) != 0) {
                int n = func_ov002_021c3270(other);
                if (n != 0) {
                    Ov002CardWord *s = &data_ov002_022cf08c.players[player & 1].slots[i].card;
                    func_ov002_021df53c(player, i, s->index * 2 + s->player);
                    func_ov002_021df848(other, n * 100, 1, 0x1491);
                    i = data_ov002_022cf08c.scanIndex;
                    data_ov002_022cf08c.scanIndex = i + 1;
                    return 0;
                }
            }
            i = data_ov002_022cf08c.scanIndex + 1;
            data_ov002_022cf08c.scanIndex = i;
        } while (i < 10);
    }
    return 1;
}
