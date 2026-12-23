#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern int func_ov002_021c33e4(int a, int b, int c);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224bbd8(int arg0, int arg1) {
    unsigned int i = 0;
    Ov002CardWord *p;
    if (i < data_ov002_022cf16c.players[arg0 & 1].graveCount) {
        p = data_ov002_022cf16c.players[arg0 & 1].grave;
        do {
            if (func_0202b878(p->id) == func_0202b878(arg1)) {
                if (func_ov002_021c33e4(arg0, arg0, i) != 0) {
                    func_ov002_02253458(arg0, 14, i);
                }
            }
            i++;
            p++;
        } while (i < data_ov002_022cf16c.players[arg0 & 1].graveCount);
    }
}
