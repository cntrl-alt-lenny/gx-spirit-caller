/* func_ov004_021cf520: push the 2211230 record's value (021cebac) into the
 * 021c9fc4 sink (mode 2, 224x164, flag 1). */
#include "../game/ov004_core.h"

extern int func_ov004_021cebac(void);
extern void func_ov004_021c9fc4(void *a, int b, int c, int d, int e, int f);

void func_ov004_021cf520(void) {
    func_ov004_021c9fc4(&data_ov004_0220b2a0.sprites, 2, 224, 164, 1, func_ov004_021cebac());
}
