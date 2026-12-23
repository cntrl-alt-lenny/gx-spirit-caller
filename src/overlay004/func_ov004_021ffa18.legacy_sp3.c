#include "ov004_wifi.h"

extern void *NNS_FndCreateExpHeapEx(unsigned int start, unsigned int len, int arg);

void func_ov004_021ffa18(void *buf) {
    MI_CpuFill8(buf, 0, 0x40000);
    data_ov004_02293c88 = NNS_FndCreateExpHeapEx((unsigned int)buf, 0x40000, 0);
    if (data_ov004_02293c88 == 0) {
        func_02093bfc();
    }
}
