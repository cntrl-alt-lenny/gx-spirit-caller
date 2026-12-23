#include "ov004_wifi.h"

void func_ov004_021feafc(void) {
    data_ov004_02293a20 = func_ov004_021ff71c(0x18, 4);
    func_0208e2f4(UI_REG_BLDCNT, 0x3f, 0x10);
    func_0208e2f4(UI_REG_BLDCNT_SUB, 0x3f, 0x10);
}
