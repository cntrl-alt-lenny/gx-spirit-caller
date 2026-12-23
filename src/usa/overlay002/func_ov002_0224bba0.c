#include "../game/ov002_duel.h"

extern int func_0202b824(int x);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_02253370(int a, int b, int c);

void func_ov002_0224bba0(int arg0, int arg1) {
    unsigned int i = 0;
    Ov002CardWord *p;

    if (i < data_ov002_022cf08c.players[arg0 & 1].graveCount) {
        p = data_ov002_022cf08c.players[arg0 & 1].grave;
        do {
            if (func_0202b824(p->id) == 13 && arg1 != p->id) {
                if (func_ov002_021c3304(arg0, arg0, i) != 0) {
                    func_ov002_02253370(arg0, 14, i);
                }
            }
            i++;
            p++;
        } while (i < data_ov002_022cf08c.players[arg0 & 1].graveCount);
    }
}
