#include "ov004_wifi.h"

extern void func_ov004_021e4aec(int mode);

void func_ov004_021e52e0(void) {
    func_ov004_021e4aec(data_ov004_02293b1c->page == 2 ? 0 : 2);
    func_ov004_021f8be8(1);
}
