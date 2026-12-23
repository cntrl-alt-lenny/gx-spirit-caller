#include "../game/ov002_duel.h"

struct ce288 { char _a[1448]; int state; int cnt; };
struct arg { unsigned short a; unsigned short b0 : 1; unsigned short b1 : 15; };

extern struct ce288 data_ov002_022ce1a8;

extern unsigned func_ov002_021afff0(int a);
extern void func_ov002_021e15b4(int a, int b, int c, int d);
extern void func_ov002_021e2a4c();
extern void func_ov002_021e2b6c();

int func_ov002_02236638(struct arg *p) {
    unsigned r;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        func_ov002_021e2a4c();
        data_ov002_022ce1a8.cnt = 0;
        return 0x7f;
    case 0x7f:
        if (data_ov002_022ce1a8.cnt++ >= 2) return 0x7e;
        r = func_ov002_021afff0(data_ov002_022cf08c.players[(1 - p->b0) & 1].extraCount);
        {
            int i = 1 - p->b0;
            func_ov002_021e15b4(i, data_ov002_022cf08c.players[i & 1].extra[r].id, 0, 1);
        }
        return 0x7f;
    case 0x7e:
        func_ov002_021e2b6c();
        return 0;
    }
    return 0;
}
