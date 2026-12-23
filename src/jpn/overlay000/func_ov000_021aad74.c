/* func_ov000_021aad74: Fill32(0, &data_ov000_021c744c, 0x4) — zero a 4-byte slot. */

#include <nitro/mi.h>

extern char data_ov000_021c744c[];

void func_ov000_021aad74(void) {
    Fill32(0, data_ov000_021c744c, 0x4);
}
