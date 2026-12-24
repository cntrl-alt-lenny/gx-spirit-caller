#include "../game/ov002_duel.h"

struct Obj { u16 id; u16 side:1; u16 slot:5; u16 rest:10; };
struct State { char pad[0x5b4]; int step; };
extern struct State data_ov002_022ce1a8;

extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021dea94(int arg0, int arg1);
extern int func_ov002_022574e0(int a0, int a1, int a2);
extern void func_ov002_022592c0(int a, int b, int c);
extern int func_ov002_0225930c(void);
int func_ov002_021f9ba4(struct Obj *self) {
    switch (data_ov002_022ce1a8.step) {
    case 0:
        func_ov002_021ae320(self->side, 0x12);
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        func_ov002_022592c0(self->side, 1, (int)func_ov002_022574e0);
        data_ov002_022ce1a8.step++;
        return 0;
    case 2:
        if (func_ov002_0225930c()) {
            int player = data_ov002_022cf08c.selectedPlayer;
            int slot = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
            int target = slot + (player << 4);
            int source = self->slot + (self->side << 4);
            unsigned mask = 1u << target;
            mask |= 1u << source;
            func_ov002_021dea94(self->side, mask);
            data_ov002_022ce1a8.step++;
            return 0;
        }
        data_ov002_022ce1a8.step--;
        return 0;
    default: return 1;
    }
}
