#include "ov004_wifi.h"

extern void *func_0207d3f4(unsigned int start, unsigned int len, int arg);

void func_ov004_021ff7b8(void *buf) {
    func_02094500(buf, 0, 0x40000);
    data_ov004_02293a28 = func_0207d3f4((unsigned int)buf, 0x40000, 0);
    if (data_ov004_02293a28 == 0) {
        func_02093b08();
    }
}
