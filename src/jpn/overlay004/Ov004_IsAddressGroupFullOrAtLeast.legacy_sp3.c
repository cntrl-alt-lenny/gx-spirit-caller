#include "ov004_wifi.h"
#include <runtime/stdio.h>

int Ov004_IsAddressGroupFullOrAtLeast(int limit) {
    u8 buf[4];
    u8 *code;
    int i;

    code = &gOv004_AddressEntry->digits[gOv004_AddressEntry->position * 3];
    if (code[0] != 0 && code[0] != ' ') {
        return 1;
    }
    MI_CpuCopyBytes(code, buf, 3);
    buf[3] = 0;
    for (i = 0; i < 3; i++) {
        if (buf[i] != 0) {
            break;
        }
        buf[i] = ' ';
    }
    return atol((const char *)buf) >= limit;
}
