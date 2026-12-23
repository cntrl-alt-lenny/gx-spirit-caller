#include "ov002_core.h"
extern int func_0202e1e0(int a);
extern int func_0202b824(int a);
extern int func_ov002_021c3528(int a, int b, int c);
extern int func_ov002_021c97ac(int a, int b, int c);
struct Pl { unsigned cnt; char pad[0x864]; };
extern struct Pl data_ov002_022cf0a8[];
void func_ov002_02251d0c(int player) {
    unsigned i;
    char *p;
    char *base;
    i = 0;
    if (i < data_ov002_022cf0a8[player & 1].cnt) {
        base = data_ov002_022cf08c + (player & 1) * 0x868;
        p = base + 0x5d0;
        do {
            int id = ((struct Ov002Slot *)p)->id;
            if (func_0202e1e0(id) != 0 && func_0202b824(id) == 17 &&
                func_ov002_021c3528(player, player, i) != 0 &&
                func_ov002_021c97ac(player, 15, i) != 0)
                func_ov002_02253370(player, 15, i);
            i++;
            p += 4;
        } while (i < *(unsigned *)(base + 0x1c));
    }
}
