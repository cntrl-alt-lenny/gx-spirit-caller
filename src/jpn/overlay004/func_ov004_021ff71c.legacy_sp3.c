#include "ov004_wifi.h"

void *func_ov004_021ff71c(u32 size, int align) {
    void *p = func_ov004_021ff740(size, align);
    MI_CpuFill8(p, 0, size);
    return p;
}
