#include "ov004_wifi.h"

extern void func_ov004_021fa84c(void);
extern void func_ov004_021f37c4(void);

void func_ov004_021f37f0(void) {
    if (func_ov004_021fa838() != 0) {
        return;
    }
    func_ov004_021f8be8(6);
    func_ov004_021fa84c();
    func_ov004_021e7958(func_ov004_021f37c4);
}
