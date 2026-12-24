#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct S0223dad0;
struct State { char pad[0x5b8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern int func_ov002_0228de2c(struct Self *, int, int);
extern void func_ov002_0223d9e0(struct S0223dad0 *, unsigned short);
extern void func_ov002_021ae320(int, int);
extern int func_ov002_021e8928(void *, int, int);
extern void Ov002_StartSlotSelection(int, int, int);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AddTarget(struct Self *, int, int);
extern int func_ov002_021ae434(int, int, int, int, int, u32);
extern void func_ov002_0226afe0(int, int, int);
int Ov002_Choose7Completed(struct Self *self, int arg1) {
    if (data_ov002_022cd664[self->side] == 1) {
        func_ov002_0228de2c(self, arg1, 0x10d3);
        func_ov002_0223d9e0((struct S0223dad0 *)self, 1);
        return 1;
    }
    switch (data_ov002_022ce1a8.state) {
    case 0:
        func_ov002_021ae320(self->side, 0x65);
        Ov002_StartSlotSelection(self->side, self->id, (int)func_ov002_021e8928);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            data_ov002_022ce1a8.state++;
            return 0;
        }
        data_ov002_022ce1a8.state--;
        return 0;
    case 2:
        func_ov002_021ae434(0x7f, 0x198, 0x199, 0, 0, 0xf);
        data_ov002_022ce1a8.state++;
        return 0;
    case 3:
        func_ov002_0223d9e0((struct S0223dad0 *)self, (u16)(data_ov002_022cf08c.dialogResult + 1));
        func_ov002_0226afe0(1 - self->side, self->id, data_ov002_022cf08c.dialogResult);
        return 1;
    }
    return 0;
}
