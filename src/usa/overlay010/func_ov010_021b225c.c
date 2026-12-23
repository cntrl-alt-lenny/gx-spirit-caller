/* func_ov010_021b225c: family f83d4ff8 — zero a 0xa4-byte global via
 * Fill32, run a reset helper on self, then clear self's first word.
 */

#include <nitro/mi.h>

extern char data_ov010_021b8b2c[];
extern void Ov005_ClearScrollBar(void *self);

void func_ov010_021b225c(int *self) {
    Fill32(0, data_ov010_021b8b2c, 0xa4);
    Ov005_ClearScrollBar(self);
    *self = 0;
}
