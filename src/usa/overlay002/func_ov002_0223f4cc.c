#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5b8]; int step; };
extern struct State data_ov002_022ce1a8;

extern void func_ov002_0223dbd0(struct Self *self, int side, int slot);
extern void func_ov002_0223e12c(struct Self *self, int arg1);
extern int func_ov002_022574e0(int a0, int a1, int a2);
extern int func_ov002_022576f4(void *self);
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
int func_ov002_0223f4cc(struct Self *self, int arg1) {
    switch (data_ov002_022ce1a8.step) {
    case 0:
        if (func_ov002_022576f4(self) == 0) return 1;
        func_ov002_0223e12c(self, arg1);
        func_ov002_02259274(self->side, self->id, (int)func_ov002_022574e0);
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        if (func_ov002_0225930c() != 0) {
            func_ov002_0223dbd0(self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            return 1;
        }
        data_ov002_022ce1a8.step--;
        return 0;
    }
    return 1;
}
