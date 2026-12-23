#include "game/ov002_duel.h"

extern int func_ov002_021baca8(int player, int idx, int arg);
extern int func_ov002_021c3350(int player);
extern void func_ov002_021df62c(int player, int idx, int val);
extern int func_ov002_021df938(int player, int val, int a, int b);

int func_ov002_02266ef8(int player)
{
    unsigned int i;
    int other;

    if (data_ov002_022cf16c.scanIndex == 0) {
        data_ov002_022cf16c.scanIndex = 5;
    }

    i = data_ov002_022cf16c.scanIndex;
    if (i < 10) {
        other = 1 - player;
        do {
            if (func_ov002_021baca8(player, i, 0x1491) != 0) {
                int n = func_ov002_021c3350(other);
                if (n != 0) {
                    Ov002CardWord *s = &data_ov002_022cf16c.players[player & 1].slots[i].card;
                    func_ov002_021df62c(player, i, s->index * 2 + s->player);
                    func_ov002_021df938(other, n * 100, 1, 0x1491);
                    i = data_ov002_022cf16c.scanIndex;
                    data_ov002_022cf16c.scanIndex = i + 1;
                    return 0;
                }
            }
            i = data_ov002_022cf16c.scanIndex + 1;
            data_ov002_022cf16c.scanIndex = i;
        } while (i < 10);
    }
    return 1;
}
