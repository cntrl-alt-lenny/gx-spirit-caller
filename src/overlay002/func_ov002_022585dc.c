#include "game/ov002_duel.h"

extern void func_ov002_021ae400(int a, int b);
extern int func_ov002_021ae484(int x);
extern void func_ov002_021d479c(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);

void func_ov002_022585dc(void)
{
    switch (data_ov002_022cf16c.actionState) {
    case 0:
        if (data_ov002_022cf16c.turnCount + 1 < 10) {
            func_ov002_021ae400(data_ov002_022cf16c.selectionPlayer, 0x52);
            data_ov002_022cf16c.selectionDone = 0;
        } else {
            func_ov002_021ae484(6);
            data_ov002_022cf16c.actionState = data_ov002_022cf16c.actionState + 1;
        }
        break;
    case 1:
        if (data_ov002_022cf16c.dialogResult != 0) {
            func_ov002_021d479c((unsigned short)((data_ov002_022cf16c.selectedPlayer != 0 ? 0x8000 : 0) | 0x23), 10, 0, 0);
        }
        data_ov002_022cf16c.selectionDone = 0;
        break;
    }
}
