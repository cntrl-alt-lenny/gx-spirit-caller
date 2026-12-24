#include "../game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 :15; u16 pad[2]; u16 masks[2]; u16 value; };
struct node;
struct Node;
struct State { char pad[0x5a8]; int step; int count; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern int func_ov002_0223de48(struct Node *self, int idx, int *out);
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern int func_ov002_021c8400(int player, int slot);
extern int func_ov002_02257790(void *self, int (*fn)());
extern int func_ov002_021e7494(void *arg0, int arg1, int arg2);
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021ae3a4(int x);
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
extern void func_ov002_021d864c(int arg0, int arg1);
extern int func_ov002_021de8d0(int a, int b);
int func_ov002_02239a78(struct Self *self) {
    switch (data_ov002_022ce1a8.step) {
    case 0x80: {
        unsigned int result;
        unsigned short half;
        int a, b;
        if (func_ov002_0223de48((struct Node *)self, 0, 0) != 0) {
            result = func_ov002_0223dda4((struct node *)self, 0);
            a = result & 0xff;
            half = (unsigned short)result;
            b = (half >> 8) & 0xff;
            if (func_ov002_02257564((int)self, a, b) != 0) {
                self->masks[1] = 0;
                self->masks[0] = 0;
                self->value = func_ov002_021c8400(a, b);
                data_ov002_022ce1a8.count = 0;
                return 0x7f;
            }
        }
        return 0;
    }
    case 0x7f:
        if (func_ov002_02257790(self, func_ov002_021e7494) == 0) return 0x7c;
        if (data_ov002_022ce1a8.count == 0) {
            func_ov002_021ae320(self->player, 0x61);
            data_ov002_022cf08c.dialogResult = 1;
        } else {
            if (data_ov002_022cd664[self->player] == 1) data_ov002_022cf08c.dialogResult = 1;
            else func_ov002_021ae3a4(0x75);
        }
        return 0x7e;
    case 0x7e:
        if (data_ov002_022cf08c.dialogResult == 0) return 0x7c;
        func_ov002_02259274(self->player, self->id, (int)func_ov002_021e7494);
        return 0x7d;
    case 0x7d:
        if (func_ov002_0225930c() != 0) {
            int side = data_ov002_022cf08c.selectedPlayer;
            int index = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
            self->masks[side] |= 1 << index;
            func_ov002_021d864c(side, index);
            data_ov002_022ce1a8.count++;
            return data_ov002_022ce1a8.count < 2 ? 0x7f : 0x7c;
        }
        return 0x7f;
    case 0x7c:
        func_ov002_021de8d0((int)self, self->masks[0] | (self->masks[1] << 16));
        return 0;
    }
    return 0;
}
