/* func_ov004_021ce0dc: negate the per-index signed field b500[idx*4 + 0x68]
 * when its b568 enable entry is positive. */
#include "../game/ov004_core.h"

void func_ov004_021ce0dc(int idx) {
    int *timer = data_ov004_0220b2a0.panelTimer;
    Ov004Scene *b = &data_ov004_0220b2a0;
    if (timer[idx] <= 0) return;
    b->panelTimer[idx] = -b->panelTimer[idx];
}
