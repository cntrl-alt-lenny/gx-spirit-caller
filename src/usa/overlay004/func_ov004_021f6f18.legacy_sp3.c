#include "ov004_wifi.h"

UiTask *func_ov004_021f6f18(const void *a, int b, int c) {
    data_ov004_022939c0.src = (const u8 *)a + (b << 5);
    data_ov004_022939c0.dst = (void *)((c << 5) + 0x5000000);
    return func_ov004_02200900(1, func_ov004_021f6ee8, 0, 0x78);
}
