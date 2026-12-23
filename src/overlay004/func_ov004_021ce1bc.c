/* func_ov004_021ce1bc: negate the per-index signed field b500[idx*4 + 0x68]
 * when its b568 enable entry is positive. */
#include "game/ov004_core.h"

void func_ov004_021ce1bc(int idx) {
    int *timer = data_ov004_0220b500.panelTimer;
    Ov004Scene *b = &data_ov004_0220b500;
    if (timer[idx] <= 0) return;
    b->panelTimer[idx] = -b->panelTimer[idx];
}
