#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern int func_0202e234(int x);
extern int func_ov002_021c33e4(int a, int b, int c);
extern void func_ov002_02253458(int a, int b, int c);

void func_ov002_0224b9cc(int player, int arg1, int mode) {
    if (mode == 0) {
        unsigned int i = 0;
        Ov002CardWord *p;
        if (data_ov002_022cf16c.players[player & 1].graveCount > i) {
            p = data_ov002_022cf16c.players[player & 1].grave;
            do {
                if (func_0202b878(p->id) == 2 && func_ov002_021c33e4(player, player, i) != 0) {
                    func_ov002_02253458(player, 14, i);
                }
                i++;
                p++;
            } while (i < data_ov002_022cf16c.players[player & 1].graveCount);
        }
    } else {
        Ov002CardWord *p;
        Ov002Player *s;
        int other = 1 - player;
        unsigned int i = 0;
        if (data_ov002_022cf16c.players[other & 1].graveCount > i) {
            s = &data_ov002_022cf16c.players[other & 1];
            p = s->grave;
            do {
                if (func_0202e234(p->id) != 0) {
                    func_ov002_02253458(other, 14, i);
                }
                i++;
                p++;
            } while (i < s->graveCount);
        }
    }
}
