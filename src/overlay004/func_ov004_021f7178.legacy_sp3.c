#include "ov004_wifi.h"

UiTask *func_ov004_021f7178(const void *a, int b, int c) {
    data_ov004_02293c20.src = (const u8 *)a + (b << 5);
    data_ov004_02293c20.dst = (void *)((c << 5) + 0x5000000);
    return func_ov004_02200b60(1, func_ov004_021f7148, 0, 0x78);
}
