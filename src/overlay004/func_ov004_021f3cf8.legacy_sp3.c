#include "ov004_wifi.h"

int func_ov004_021f3cf8(void) {
    return ((*(unsigned short *)0x027fffa8 & 0x8000) >> 15) ? 1 : 0;
}
