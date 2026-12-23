#include "../game/ov002_duel.h"

struct State { char pad[0x5a8]; int state; int count; };
struct Self { u16 value; u16 bit:1; u16 :15; };
extern struct State data_ov002_022ce1a8;

extern void func_ov002_021d7880(void *arg0, int arg1, int arg2);
extern int func_ov002_021e0f5c();
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c();
extern void func_ov002_0226aea4(int arg0, int arg1, int arg2);
int func_ov002_022222c8(struct Self *self) {
    int x = data_ov002_022cf08c.turnPlayer ^ data_ov002_022ce1a8.count;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (data_ov002_022cf08c.players[0].handCount == 0 || data_ov002_022cf08c.players[1].handCount == 0) return 0;
        data_ov002_022ce1a8.count = 0;
        func_ov002_021e2a4c(0);
        return 0x7f;
    case 0x7f:
        func_ov002_0226aea4(x, self->value, 1);
        return 0x7e;
    case 0x7e:
        func_ov002_021d7880((void *)(1-x), data_ov002_022cf08c.replyValues[0], (1-x) != self->bit);
        return 0x7d;
    case 0x7d:
        if (++data_ov002_022ce1a8.count < 2) return 0x7f;
        func_ov002_021e2b6c();
        return 0x7c;
    case 0x7c:
        func_ov002_021e2a4c(x);
        func_ov002_021e0f5c(self->bit, 1);
        func_ov002_021e0f5c(1-self->bit, 1);
        func_ov002_021e2b6c();
        return 0;
    default: return 0;
    }
}
