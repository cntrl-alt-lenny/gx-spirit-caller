#include "ov004_wifi.h"

extern void func_ov004_021f23c0(void);

void func_ov004_021f23d8(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    func_ov004_021e7958(func_ov004_021f23c0);
}
