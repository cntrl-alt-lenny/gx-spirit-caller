#include "ov004_wifi.h"

int Ov004_IsLidClosedInWarpStep3(void) {
    return ((*(u16 *)0x027fffa8 & 0x8000) >> 15) ? 1 : 0;
}
