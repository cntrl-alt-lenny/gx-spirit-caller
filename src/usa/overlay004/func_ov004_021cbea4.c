/* func_ov004_021cbea4: lay out the b500.9C panel (021c9fc4, slot 1 if active) +
 * the 50x10 frame (021cb698); draw the 36/3 caption (021cb488) when unk90<0.
 * Sibling of 021da684. */
#include "../game/ov004_core.h"

extern void func_ov004_021c9fc4(int a, int b, int c, int d, int e, int f);
extern void func_ov004_021cb698(int a, int b, int c, int d, int e);
extern void func_ov004_021cb488(int a, int b, int c, int d);

void func_ov004_021cbea4(void) {
    func_ov004_021c9fc4((int)&data_ov004_0220b2a0.sprites, 2, 36, 3, 2,
                        ((data_ov004_0220b2a0.unk9c > 0) ? 1 : 0) + 9);
    func_ov004_021cb698(50, 10, 0, 3, 128);
    if (data_ov004_0220b2a0.selection >= 0) return;
    func_ov004_021cb488(36, 3, 157, 26);
}
