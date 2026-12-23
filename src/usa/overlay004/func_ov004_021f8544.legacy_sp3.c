#include "ov004_wifi.h"

extern const char data_ov004_0220ae44[];

static inline void Format(char *dst, const unsigned char *a) {
    OS_SPrintf(dst, data_ov004_0220ae44, a[0], a[1], a[2], a[3]);
}

void func_ov004_021f8544(char *dst) {
    Format(dst, data_ov004_022939d0->current.subnetMask);
}
