#include "../game/ov002_duel.h"

extern int data_ov002_022cd664[];
extern int data_ov002_022cd444;
extern int func_ov002_021b3dec(int arg0, int arg1, int arg2);
extern void func_ov002_021d46ac(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void func_ov002_021e2c30(int arg0, int arg1, int arg2);
extern void *func_ov002_0229cc4c(void *dst, int size);
int func_ov002_02265af0(void) {
    int side = data_ov002_022cf08c.turnPlayer;
    switch (data_ov002_022cf08c.stepState) {
    case 0:
        func_ov002_021d46ac((side != 0 ? 0x8000 : 0) | 2, 0, 0, 0);
        if (data_ov002_022cd664[side] == 1)
            func_ov002_0229cc4c(&data_ov002_022cd444, 0x218);
        data_ov002_022cf08c.stepState++;
        return 0;
    case 1:
        if (func_ov002_021b3dec(side, 0xb, 0x1356) != 0)
            func_ov002_021e2c30(side, 0x18, 1);
        if (data_ov002_022cf08c.duelKind != 1 && data_ov002_022cf08c.turnCount == data_ov002_022cf08c.timeUpTurn + 1)
            func_ov002_021d46ac((side != 0 ? 0x8000 : 0) | 0xb, 1, 0, 0);
        if (data_ov002_022cf08c.turnCount == data_ov002_022cf08c.timeUpTurn + 4)
            func_ov002_021d46ac((side != 0 ? 0x8000 : 0) | 0xb, 2, 0, 0);
        break;
    }
    return 1;
}
