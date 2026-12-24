#include "../game/ov002_duel.h"
#include "ov002_core.h"

extern int Ov002_GoesToGrave(int arg0);

extern int Card_IsFusion(int id);
extern void func_ov002_02244efc(int a, int b);
extern void Ov002_QueueMoveCopyDeckToGrave(int a, int b, int c);

void Ov002_QueueRemoveFromPlayOrSendToGrave(int arg0, int idx, int arg2) {
    int id = data_ov002_022cf08c.records[idx].id;

    if (Ov002_GoesToGrave(idx) == 0) {
        int cmd = (Card_IsFusion(id) != 0) ? 0xc : 0xd;
        int gateFlag = (arg2 != 0) ? 1 : 0;
        int packed = (arg0 != 0) ? 0x8000 : 0;
        packed |= 0x33;
        Ov002_QueueCommand((unsigned short)packed, (unsigned short)cmd, (unsigned short)gateFlag, (unsigned short)idx);
        func_ov002_02244efc(0x24, 0);
    } else {
        Ov002_QueueMoveCopyDeckToGrave(arg0, idx, arg2);
    }
}
