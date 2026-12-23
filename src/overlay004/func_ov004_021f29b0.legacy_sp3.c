#include "ov004_wifi.h"

extern void func_ov004_021f29ac(void);
extern void func_ov004_021f29a8(void);
extern void func_ov004_021f2964(void);

void func_ov004_021f29b0(void) {
    func_ov004_021f29ac();
    func_ov004_021f29a8();
    if (func_ov004_021fa81c() != 0) {
        return;
    }
    func_ov004_021e7958(func_ov004_021f2964);
}
