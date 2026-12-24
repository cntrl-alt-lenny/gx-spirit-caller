#include "../game/ov002_duel.h"

extern void func_ov002_021ae320(int a, int b);
extern int Ov002_AskYesNo(int x);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);

void func_ov002_022584f4(void)
{
    switch (data_ov002_022cf08c.actionState) {
    case 0:
        if (data_ov002_022cf08c.turnCount + 1 < 10) {
            func_ov002_021ae320(data_ov002_022cf08c.selectionPlayer, 0x52);
            data_ov002_022cf08c.selectionDone = 0;
        } else {
            Ov002_AskYesNo(6);
            data_ov002_022cf08c.actionState = data_ov002_022cf08c.actionState + 1;
        }
        break;
    case 1:
        if (data_ov002_022cf08c.dialogResult != 0) {
            Ov002_QueueCommand((unsigned short)((data_ov002_022cf08c.selectedPlayer != 0 ? 0x8000 : 0) | 0x23), 10, 0, 0);
        }
        data_ov002_022cf08c.selectionDone = 0;
        break;
    }
}
