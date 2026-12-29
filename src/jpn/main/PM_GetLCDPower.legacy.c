#include "../game/power.h"

int PM_GetLCDPower(void) {
    return (*(volatile unsigned short *)0x4000304 & 1) != 0;
}
