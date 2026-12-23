#include "ov004_wifi.h"

int func_ov004_021ec3dc(void) {
    return ((*(unsigned short *)0x027fffa8 & 0x8000) >> 15) ? 1 : 0;
}
