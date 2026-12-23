/* func_ov015_021b225c: family f83d4ff8 sibling of ov010_021b225c (same
 * address, overlapping overlay). Identical shape, same cross-overlay
 * global + helper.
 */

#include <nitro/mi.h>

extern char data_ov015_021b5c2c[];
extern void Ov005_ClearScrollBar(void *self);

void func_ov015_021b225c(int *self) {
    Fill32(0, data_ov015_021b5c2c, 0xa4);
    Ov005_ClearScrollBar(self);
    *self = 0;
}
