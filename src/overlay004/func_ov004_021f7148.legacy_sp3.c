#include "ov004_wifi.h"

extern void func_020944a4(const void *src, void *dst, u32 size);

void func_ov004_021f7148(void *task, void *arg) {
    func_020944a4(data_ov004_02293c20.src, data_ov004_02293c20.dst, 0x20);
    func_ov004_02200aac(1, task);
}
