/* func_ov002_021dec64: test bit (arg2 + arg1*16) of the mask returned by
 * Ov002_MoveSlotsByEffect(arg0, mask, arg4, sameplayer?0:0x40000). */
#include "ov002_core.h"
extern int Ov002_MoveSlotsByEffect(int a, int mask, int kind, int flags);
int func_ov002_021dec64(int arg0, int arg1, int arg2, int arg3, int arg4) {
    int mask = 1 << (arg2 + arg1 * 16);
    return (Ov002_MoveSlotsByEffect(arg0, mask, arg4, arg1 != arg3 ? 262144 : 0) & mask) != 0;
}
