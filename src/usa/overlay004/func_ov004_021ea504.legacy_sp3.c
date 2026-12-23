#include "ov004_wifi.h"

extern void func_02093720(int count);
extern int func_0209ad68(void);

void func_ov004_021ea504(void) {
    if (func_ov004_021feac4(1)) return;
    if (func_ov004_021feac4(0)) return;
    func_02093720(0x1000000);
    func_0209ad68();
}
