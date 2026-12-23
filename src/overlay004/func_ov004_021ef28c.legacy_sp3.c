#include "ov004_wifi.h"

extern void func_ov004_021e72c4(void);
extern void func_ov004_021ef1e0(void);

void func_ov004_021ef28c(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    func_ov004_021e72c4();
    func_ov004_021f8be8(0x15);
    func_ov004_021e7958(func_ov004_021ef1e0);
}
