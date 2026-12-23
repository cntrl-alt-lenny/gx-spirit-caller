#include "ov004_wifi.h"

extern const char data_ov004_0220b0a4[];

static inline void Format(char *dst, const unsigned char *a) {
    OS_SPrintf(dst, data_ov004_0220b0a4, a[0], a[1], a[2], a[3]);
}

void func_ov004_021f87a4(char *dst) {
    Format(dst, data_ov004_02293c30->current.subnetMask);
}
