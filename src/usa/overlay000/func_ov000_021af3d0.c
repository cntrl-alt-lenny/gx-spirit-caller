/* func_ov000_021af3d0: Fill32(0, &data_ov000_021c74b4, 0x30) — zero a 48-byte slot. */

#include <nitro/mi.h>

extern char data_ov000_021c74b4[];

void func_ov000_021af3d0(void) {
    Fill32(0, data_ov000_021c74b4, 0x30);
}
