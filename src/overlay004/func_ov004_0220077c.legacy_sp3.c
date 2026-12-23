#include "ov004_wifi.h"

extern int func_0209a92c(int *value);
extern int func_0209a9b8(int a0);

void func_ov004_0220077c(void) {
    int value;

    if (func_0209a92c(&value) != 0) {
        return;
    }
    if (value == 0xf) {
        return;
    }
    func_0209a9b8(0xf);
}
