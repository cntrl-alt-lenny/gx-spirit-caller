#include "../game/ov002_duel.h"

struct Node {
    unsigned short f0;
    unsigned short side:1; unsigned short :15;
    unsigned short :2; unsigned short blocked:1; unsigned short :13;
    unsigned short f6;
    unsigned short previous;
};
struct State { char pad[0x5a8]; int state; };

extern struct State data_ov002_022ce1a8;

extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021d86b4(int arg0, int arg1, int arg2);
extern void func_ov002_021df618(int arg0, int arg1);
extern void func_ov002_021e269c(int arg0, int arg1);
extern int func_ov002_02216440(int a0, int a1);
extern void func_ov002_02259204(int arg0);
extern int func_ov002_0225930c(void);
int func_ov002_02216470(struct Node *self) {
    int side;
    int blocked = self->blocked;
    int previous = self->previous & 1;
    if (blocked) return 0;
    side = self->side;
    if (previous == side) return 0;
    if (data_ov002_022cf08c.players[(1-side)&1].handCount == 0) return 0;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        func_ov002_021ae320(side, 0xf4);
        func_ov002_02259204((int)func_ov002_02216440);
        return 0x7f;
    case 0x7f:
        if (func_ov002_0225930c() == 0) return 0x80;
        {
            int side2 = data_ov002_022cf08c.selectedPlayer;
            Ov002CardWord *keys = data_ov002_022cf08c.players[side2&1].hand;
            int index = data_ov002_022cf08c.selectedIndex;
            func_ov002_021d86b4(side2, 0xb, keys[index].index*2+keys[index].player);
            func_ov002_021df618(side2, keys[index].id);
            func_ov002_021e269c(side2, keys[index].index*2+keys[index].player);
        }
        return 0;
    }
    return 0;
}
