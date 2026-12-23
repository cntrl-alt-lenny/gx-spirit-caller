#include "ov004_wifi.h"

extern int func_0209a838(int *value);
extern int PMi_SendLEDPatternCommand(int a0);

void func_ov004_0220051c(void) {
    int value;

    if (func_0209a838(&value) != 0) {
        return;
    }
    if (value == 0xf) {
        return;
    }
    PMi_SendLEDPatternCommand(0xf);
}
