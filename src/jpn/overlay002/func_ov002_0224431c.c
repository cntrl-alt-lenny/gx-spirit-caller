#include "../game/ov002_duel.h"

struct Self {
    unsigned short id;
    unsigned short bit : 1;
    unsigned short rest : 15;
};
struct State { char pad[0x5b8]; int state; };
extern struct State data_ov002_022ce1a8;

extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_0223dbd0(struct Self *self, int side, int slot);
extern int func_ov002_0223fc8c(void *arg0, int arg1, int arg2);
extern int func_ov002_022574e0(int a0, int a1, int a2);
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);

int func_ov002_0224431c(struct Self *self) {
    int side, slot;
    switch (data_ov002_022ce1a8.state) {
    case 0:
        for (side = 0; side < 2; side++) {
            for (slot = 0; slot <= 4; slot++) {
                if (func_ov002_022574e0((int)self, side, slot)) {
                    func_ov002_0223dbd0(self, side, slot);
                    data_ov002_022ce1a8.state++;
                    return 0;
                }
            }
        }
        return 1;
    case 1:
        func_ov002_021ae320(self->bit, 0x7b);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        func_ov002_02259274(self->bit, self->id, (int)func_ov002_0223fc8c);
        data_ov002_022ce1a8.state++;
        return 0;
    case 3:
        if (func_ov002_0225930c()) {
            func_ov002_0223dbd0(self, data_ov002_022cf08c.selectedPlayer,
                data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            return 1;
        }
        data_ov002_022ce1a8.state -= 2;
        return 0;
    default:
        return 1;
    }
}
