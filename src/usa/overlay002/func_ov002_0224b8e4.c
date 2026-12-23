#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int id);
extern int func_0202e1e0(int x);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_02253370(int a, int b, int c);

void func_ov002_0224b8e4(int player, int arg1, int mode) {
    if (mode == 0) {
        unsigned int i = 0;
        Ov002CardWord *p;
        if (data_ov002_022cf08c.players[player & 1].graveCount > i) {
            p = data_ov002_022cf08c.players[player & 1].grave;
            do {
                if (func_0202b824(p->id) == 2 && func_ov002_021c3304(player, player, i) != 0) {
                    func_ov002_02253370(player, 14, i);
                }
                i++;
                p++;
            } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
        }
    } else {
        Ov002CardWord *p;
        Ov002Player *s;
        int other = 1 - player;
        unsigned int i = 0;
        if (data_ov002_022cf08c.players[other & 1].graveCount > i) {
            s = &data_ov002_022cf08c.players[other & 1];
            p = s->grave;
            do {
                if (func_0202e1e0(p->id) != 0) {
                    func_ov002_02253370(other, 14, i);
                }
                i++;
                p++;
            } while (i < s->graveCount);
        }
    }
}
