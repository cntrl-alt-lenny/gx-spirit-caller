#include "ov004_wifi.h"

s16 func_ov004_021fbeac(u16 mask) {
    short i;
    short last = 0;
    u16 count = 0;
    u16 n;

    for (i = 0; i < 16; i++) {
        if (mask & (1 << i)) {
            last = i + 1;
            count++;
        }
    }
    if (count <= 1) {
        return last;
    }
    data_ov004_02293c68->random = data_ov004_02293c68->random * 0x10dcd + 0x3039;
    n = (count * (data_ov004_02293c68->random & 0xff)) >> 8;
    for (i = 0; i < 16; i++) {
        if (mask & 1) {
            if (n == 0) {
                return i + 1;
            }
            n--;
        }
        mask >>= 1;
    }
    return 0;
}
