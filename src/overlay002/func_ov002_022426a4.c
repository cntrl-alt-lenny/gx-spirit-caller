#include "game/ov002_duel.h"

struct Self { u16 f0; u16 side:1; };
struct State { char pad[0x5b8]; int state; };
struct Context { int side; char pad[0x18]; int slot; };
extern struct State data_ov002_022ce288;
extern struct Context data_ov002_022cd3f4;
extern int data_ov002_022cd744[];

extern void func_ov002_0223dcc0(struct Self *self, int side, int slot);
extern void func_ov002_0223e21c(struct Self *self, int arg1);
extern int func_ov002_022575c8(int a0, int a1, int a2);
extern int func_ov002_022577dc(void *self);
extern void func_ov002_0225935c(int arg0, int arg1, int arg2);
extern int func_ov002_022593f4(void);
extern int func_ov002_0228df3c(struct Self *self, int arg1, int arg2);
int func_ov002_022426a4(struct Self *self, int arg1) {
    switch (data_ov002_022ce288.state) {
    case 0:
        func_ov002_0223dcc0(self, data_ov002_022cd3f4.side, data_ov002_022cd3f4.slot);
        if (data_ov002_022cd744[self->side] == 1) {
            return func_ov002_0228df3c(self, arg1, self->f0);
        }
        data_ov002_022ce288.state++;
        return 0;
    case 1:
        if (func_ov002_022577dc(self) == 0) return 1;
        func_ov002_0223e21c(self, arg1);
        func_ov002_0225935c(self->side, self->f0, (int)func_ov002_022575c8);
        data_ov002_022ce288.state++;
        return 0;
    case 2:
        if (func_ov002_022593f4() != 0) {
            func_ov002_0223dcc0(self, data_ov002_022cf16c.selectedPlayer, data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex);
            data_ov002_022ce288.state++;
            return 0;
        } else {
            data_ov002_022ce288.state--;
            return 0;
        }
    default: return 1;
    }
}
