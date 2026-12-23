#include "ov004_wifi.h"

extern void *func_0207d494(void *p, int size, int align);

void *func_ov004_021ff9a0(u32 size, int align) {
    void *ptr;
    unsigned int old;

    old = func_020905dc(1);
    ptr = func_0207d494(data_ov004_02293c88, size, align);
    if (ptr == 0) {
        func_02093bfc();
    }
    func_02090624(old);
    return ptr;
}
