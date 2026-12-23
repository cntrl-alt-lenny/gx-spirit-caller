#include "ov004_wifi.h"

extern int PMi_SendLEDPatternCommand(int a0);

int func_ov004_0220076c(void) {
    return PMi_SendLEDPatternCommand(1);
}
