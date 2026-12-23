#include "../game/ov002_duel.h"

extern int func_0202df24(int a, int b);
extern int func_0202e1e0(int x);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_02251298(int a) {
    int player = a & 1;
    u32 i = 0;
    u32 j;
    int id;
    u32 count;
    Ov002CardWord *p;
    Ov002Player *base;
    Ov002CardWord *q;
    Ov002CardWord *start;
    if (i < data_ov002_022cf08c.players[player].graveCount) {
        base = &data_ov002_022cf08c.players[(u32)player];
        p = base->grave;
        start = p;
        do {
            id = p->id;
            if (func_0202e1e0(id) != 0) {
                count = 0;
                j = 0;

                if (j < base->graveCount) {
                    q = start;
                    do {
                        if (func_0202e1e0(id) != 0) {
                            if (func_0202df24(id, q->id) != 0)
                                count++;
                        }
                        j++;
                        q++;
                    } while (j < base->graveCount);
                }
                if (count == 3) {
                    if (func_ov002_021c3304(a, a, i) != 0)
                        func_ov002_02253370(a, 14, i);
                }
            }
            i++;
            p++;
        } while (i < base->graveCount);
    }
}
