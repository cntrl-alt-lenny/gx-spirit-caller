#include "game/ov002_duel.h"
#include "ov002_core.h"

extern int func_ov002_021baca8(int a, int b, int c);
extern int func_ov002_021de480(int a, int b, int c, int d);

void func_ov002_021aa4a0(unsigned player, int idx, int arg2, int flag) {
    unsigned cur;
    Ov002Node *e;
    int lo, hi;

    cur = data_ov002_022cf16c.players[player & 1].slots[idx].chain;
    if (cur == 0)
        return;
    do {
        e = &data_ov002_022cf16c.nodes[cur];
        cur = e->next;
        if (e->kind == 10) {
            lo = e->pair & 0xff;
            hi = (e->pair >> 8) & 0xff;
            if (func_ov002_021baca8(lo, hi, arg2) != 0) {
                if (flag != 0)
                    func_ov002_021de480(lo, hi, 0, 0);
                else
                    flag = 1;
            }
        }
    } while (cur != 0);
}
