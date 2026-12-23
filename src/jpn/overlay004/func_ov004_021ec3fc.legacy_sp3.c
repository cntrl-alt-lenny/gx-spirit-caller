#include "ov004_wifi.h"

extern unsigned char data_ov004_02293948;

void func_ov004_021ec3fc(void) {
    data_ov004_02293948++;
    if (data_ov004_02293948 < 0x78) {
        return;
    }
    func_ov004_021e7744(func_ov004_021ec4bc);
}
