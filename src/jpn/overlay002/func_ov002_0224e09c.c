#include "../game/ov002_duel.h"

extern int func_0202f994(int id);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_0224e09c(int side, int unused, int excluded)
{
    unsigned int i = 0;
    Ov002CardWord *p;
    int k;
    if (!(i < data_ov002_022cf08c.players[side & 1].graveCount)) {
        return;
    }
    k = 14;
    p = data_ov002_022cf08c.players[side & 1].grave;
    do {
        if (func_0202f994(p->id) == 1) {
            if (excluded != p->index * 2 + p->player) {
                func_ov002_02253370(side, k, i);
            }
        }
        i++;
        p++;
    } while (i < data_ov002_022cf08c.players[side & 1].graveCount);
}
