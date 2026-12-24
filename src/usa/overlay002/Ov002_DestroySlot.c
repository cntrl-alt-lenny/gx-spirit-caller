/* Ov002_DestroySlot: test bit (arg2 + arg1*16) of the mask returned by
 * Ov002_DestroySlots. */
#include "ov002_core.h"
extern int Ov002_DestroySlots(int a, int mask);
int Ov002_DestroySlot(int arg0, int arg1, int arg2) {
    int mask = 1 << (arg2 + arg1 * 16);
    return (Ov002_DestroySlots(arg0, mask) & mask) != 0;
}
