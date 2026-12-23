#include "ov004_wifi.h"

extern void func_ov004_021eabb4(void);
extern void func_ov004_021eab78(void);

void func_ov004_021eac30(void) {
    func_ov004_021eabb4();
    func_ov004_021e3a0c(0x1a);
    func_ov004_021e7958(func_ov004_021eab78);
}
