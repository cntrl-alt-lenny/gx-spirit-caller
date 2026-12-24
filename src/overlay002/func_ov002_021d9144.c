/* func_ov002_021d9144: gated dispatch. If func_02030ea4(Ov002_GetSlotCardId(arg0,arg1))
 * is 0, return. Else if arg2 != 0, tail-call the Ov002_QueueCommand arg-pack with
 * kind 0x3b and tag 1. Else, require Ov002_GetSlotCounterBelowLimit(arg0,arg1) nonzero,
 * then tail-call the same arg-pack with tag 0. */
#include "ov002_core.h"

extern int Ov002_GetSlotCardId(int a, int b);
extern int func_02030ea4(int a);
extern int Ov002_GetSlotCounterBelowLimit(int a, int b);

void func_ov002_021d9144(int arg0, int arg1, int arg2) {
    int t = func_02030ea4(Ov002_GetSlotCardId(arg0, arg1));
    if (t == 0)
        return;
    if (arg2 != 0) {
        Ov002_QueueCommand((u16)((arg0 ? 0x8000 : 0) | 0x3b), (u16)arg1, 1, 0);
        return;
    }
    {
        int r = Ov002_GetSlotCounterBelowLimit(arg0, arg1);
        if (r == 0)
            return;
    }
    Ov002_QueueCommand((u16)((arg0 ? 0x8000 : 0) | 0x3b), (u16)arg1, 0, 0);
}
