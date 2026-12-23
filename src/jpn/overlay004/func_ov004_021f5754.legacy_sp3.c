#include "ov004_wifi.h"

extern unsigned char data_ov004_022939a8;

extern int func_0203cb70(void);
extern int func_0203cc08(void);

void func_ov004_021f5754(UiTask *task, void *arg)
{
    int result = func_0203cc08();
    if (result == 0) {
        return;
    }
    func_ov004_021e3e1c();
    func_ov004_021f8924();
    if (result > 0) {
        data_ov004_022939a8 = 1;
        func_ov004_021f8988(0x11);
    } else {
        func_ov004_021ef7f8(func_0203cb70());
        func_ov004_021f8988(0x12);
    }
    func_ov004_021e7744(func_ov004_021f5898);
    func_ov004_0220084c(0, task);
}
