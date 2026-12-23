#include "game/ov002_duel.h"

struct Self { u16 f0; u16 side:1; u16 rest:15; };
struct State { char pad[0x5b8]; int phase; };
struct Context { int f0; int side; char pad[0x18]; int index; };
extern struct State data_ov002_022ce288;

extern struct Context data_ov002_022cd3f4;
extern int data_ov002_022cd744[];

struct S0223dad0;
extern void func_ov002_0223dad0(struct S0223dad0 *self, unsigned short val);
extern void func_ov002_0226b0d0(int arg0, int arg1, int arg2);
extern int func_ov002_021ae514(int a, int b, int c, int d, int e, int f);
int func_ov002_02243138(struct Self *self) {
    switch (data_ov002_022ce288.phase) {
    case 0:
        if (data_ov002_022cd744[self->side] == 1) {
            int side = data_ov002_022cd3f4.side;
            if (side == self->side) {
                data_ov002_022cf16c.dialogResult = 0;
            } else {
                data_ov002_022cf16c.dialogResult = data_ov002_022cf16c.players[side & 1].slots[data_ov002_022cd3f4.index].value;
            }
        } else {
            func_ov002_021ae514(0x7f, 0x198, 0x199, 0, 0, 15);
        }
        data_ov002_022ce288.phase++;
        return 0;
    case 1:
        func_ov002_0223dad0((struct S0223dad0 *)self, (u16)(data_ov002_022cf16c.dialogResult + 1));
        func_ov002_0226b0d0(1 - self->side, self->f0, data_ov002_022cf16c.dialogResult);
        return 1;
    }
    return 0;
}
