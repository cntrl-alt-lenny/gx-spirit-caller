/* func_ov004_021da684: lay out the b500.9C panel (021c9fc4) + the 50x10 frame
 * (021d9eec); when unk90 is unset (<0) also draw the 36/3 caption (021d9cdc). */
#include "../game/ov004_core.h"

extern void func_ov004_021c9fc4(int a, int b, int c, int d, int e, int f);
extern void func_ov004_021d9eec(int a, int b, int c, int d, int e);
extern void func_ov004_021d9cdc(int a, int b, int c, int d);

void func_ov004_021da684(void) {
    Ov004Scene *b = &data_ov004_0220b2a0;
    func_ov004_021c9fc4((int)&data_ov004_0220b2a0.sprites, 2, 36, 3, 2, b->unk9c + 9);
    func_ov004_021d9eec(50, 10, 0, 3, 128);
    if (b->selection >= 0) return;
    func_ov004_021d9cdc(36, 3, 157, 26);
}
