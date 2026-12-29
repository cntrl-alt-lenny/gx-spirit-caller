#include "ov004_wifi.h"
#include <runtime/stdio.h>

void Ov004_ParseAddress(const u8 *src, u8 *dst) {
    u8 buf[4];
    int i;
    int j;

    MI_CpuFill8(buf, 0, 4);
    for (i = 0; i < 4; i++) {
        MI_CpuCopyBytes(src + i * 3, buf, 3);
        for (j = 0; j < 3; j++) {
            if (buf[j] != 0) {
                break;
            }
            buf[j] = ' ';
        }
        dst[i] = atol((const char *)buf);
    }
}
