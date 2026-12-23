#include "ov004_wifi.h"

extern void *func_0207d3ac(void *p, int size, int align);

void *func_ov004_021ff740(u32 size, int align) {
    void *ptr;
    unsigned int old;

    old = func_020904f4(1);
    ptr = func_0207d3ac(data_ov004_02293a28, size, align);
    if (ptr == 0) {
        func_02093b08();
    }
    func_0209053c(old);
    return ptr;
}
