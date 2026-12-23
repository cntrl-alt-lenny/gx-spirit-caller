#include "../game/ov002_duel.h"

struct Obj {
    unsigned short f0;
    unsigned short side : 1;
    unsigned short rest : 15;
    unsigned short a : 2;
    unsigned short skip : 1;
    unsigned short b : 13;
    unsigned short f6;
    unsigned short counts[2];
};
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern void func_ov002_021d7880(void *arg0, int arg1, int arg2);
/* Original calls supply only r0 and r1 to this four-parameter thunk. */
extern int func_ov002_021e0f5c();
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c(int unused0);
int func_ov002_022159bc(struct Obj *p) {
    int i, j, side;
    int state;
    if (p->skip) return 0;
    switch (state = data_ov002_022ce1a8.state) {
    case 0x80:
        for (i = 0; i < 2; i++) {
            side = data_ov002_022cf08c.turnPlayer ^ i;
            p->counts[side] = data_ov002_022cf08c.players[side & 1].handCount;
            for (j = data_ov002_022cf08c.players[side & 1].handCount - 1; j >= 0; j--) {
                func_ov002_021d7880((void *)side, j, p->side != side ? 1 : 0);
            }
        }
        return 0x7f;
    case 0x7f:
        func_ov002_021e2a4c(state);
        func_ov002_021e0f5c(data_ov002_022cf08c.turnPlayer, p->counts[data_ov002_022cf08c.turnPlayer]);
        return 0x7e;
    case 0x7e:
        side = 1 - data_ov002_022cf08c.turnPlayer;
        func_ov002_021e2b6c(func_ov002_021e0f5c(side, p->counts[side]));
        return 0x7d;
    }
    return 0;
}
