#include "ov004_wifi.h"

extern void func_020944a4(int src, int dst, int size);
extern int data_ov004_02293c20;

void func_ov004_021f70ec(void *task) {
    func_020944a4(data_ov004_02293c20, 0x5000000, 0x200);
    func_ov004_02200aac(1, task);
}
