#include "ov004_wifi.h"

extern int func_0209a92c(int *value);
extern int PMi_SendLEDPatternCommand(int a0);

void func_ov004_0220077c(void) {
    int value;

    if (func_0209a92c(&value) != 0) {
        return;
    }
    if (value == 0xf) {
        return;
    }
    PMi_SendLEDPatternCommand(0xf);
}
