#include "ov004_wifi.h"

extern void func_ov004_021e3638(void);
extern void func_ov004_021f3ac8(void);

void func_ov004_021f3af0(void) {
    if (func_ov004_021e36b0() == -2) {
        return;
    }
    func_ov004_021e3638();
    func_ov004_021e7958(func_ov004_021f3ac8);
}
