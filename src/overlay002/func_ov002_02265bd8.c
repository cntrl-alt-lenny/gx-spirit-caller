#include "game/ov002_duel.h"

extern int data_ov002_022cd744[];
extern int data_ov002_022cd524;
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void Ov002_QueueSetPlayerFlag(int arg0, int arg1, int arg2);
extern void func_ov002_0229cd5c(void *dst, int size);
int func_ov002_02265bd8(void) {
    int side = data_ov002_022cf16c.turnPlayer;
    switch (data_ov002_022cf16c.stepState) {
    case 0:
        Ov002_QueueCommand((side != 0 ? 0x8000 : 0) | 2, 0, 0, 0);
        if (data_ov002_022cd744[side] == 1)
            func_ov002_0229cd5c(&data_ov002_022cd524, 0x218);
        data_ov002_022cf16c.stepState++;
        return 0;
    case 1:
        if (Ov002_SlotHasEffect(side, 0xb, 0x1356) != 0)
            Ov002_QueueSetPlayerFlag(side, 0x18, 1);
        if (data_ov002_022cf16c.duelKind != 1 && data_ov002_022cf16c.turnCount == data_ov002_022cf16c.timeUpTurn + 1)
            Ov002_QueueCommand((side != 0 ? 0x8000 : 0) | 0xb, 1, 0, 0);
        if (data_ov002_022cf16c.turnCount == data_ov002_022cf16c.timeUpTurn + 4)
            Ov002_QueueCommand((side != 0 ? 0x8000 : 0) | 0xb, 2, 0, 0);
        break;
    }
    return 1;
}
