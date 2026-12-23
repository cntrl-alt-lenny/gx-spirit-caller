#include "ov004_wifi.h"

extern void func_ov004_021ea904(void);
extern void func_ov004_021ea8c8(void);

void func_ov004_021ea980(void) {
    func_ov004_021ea904();
    func_ov004_021e3a0c(0x1f);
    func_ov004_021e7958(func_ov004_021ea8c8);
}
