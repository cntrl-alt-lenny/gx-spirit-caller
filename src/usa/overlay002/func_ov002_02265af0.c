#include "../game/ov002_duel.h"

extern int data_ov002_022cd664[];
extern int data_ov002_022cd444;
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void Ov002_QueueSetPlayerFlag(int arg0, int arg1, int arg2);
extern void func_ov002_0229cc4c(void *dst, int size);
int func_ov002_02265af0(void) {
    int side = data_ov002_022cf08c.turnPlayer;
    switch (data_ov002_022cf08c.stepState) {
    case 0:
        Ov002_QueueCommand((side != 0 ? 0x8000 : 0) | 2, 0, 0, 0);
        if (data_ov002_022cd664[side] == 1)
            func_ov002_0229cc4c(&data_ov002_022cd444, 0x218);
        data_ov002_022cf08c.stepState++;
        return 0;
    case 1:
        if (Ov002_SlotHasEffect(side, 0xb, 0x1356) != 0)
            Ov002_QueueSetPlayerFlag(side, 0x18, 1);
        if (data_ov002_022cf08c.duelKind != 1 && data_ov002_022cf08c.turnCount == data_ov002_022cf08c.timeUpTurn + 1)
            Ov002_QueueCommand((side != 0 ? 0x8000 : 0) | 0xb, 1, 0, 0);
        if (data_ov002_022cf08c.turnCount == data_ov002_022cf08c.timeUpTurn + 4)
            Ov002_QueueCommand((side != 0 ? 0x8000 : 0) | 0xb, 2, 0, 0);
        break;
    }
    return 1;
}
