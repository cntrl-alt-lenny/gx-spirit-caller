/* func_ov004_021da708: toggle the e500.C90 page flag (mirrored to b500.3C90);
 * on enable also clear the b500.74/7C/78 cursors. Tail-calls the 020371b8 toast. */
#include "../game/ov004_core.h"

extern void func_020371b8(int a, int b, int c, int d);

void func_ov004_021da708(void) {
    Ov004Scene *b = &data_ov004_0220b2a0;
    if (data_ov004_0220b2a0.unk3c90 != 0) {
        b->unk3c90 = 0;
    } else {
        b->unk3c90 = 1;
        b->unk74 = 0;
        b->unk7c = 0;
        b->unk78 = 0;
    }
    func_020371b8(58, -1, 0, 1);
}
