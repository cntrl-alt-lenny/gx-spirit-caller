#include "ov004_wifi.h"

extern void func_ov004_021f70ec(void *task);
extern int data_ov004_02293c20;

int func_ov004_021f711c(int a) {
    data_ov004_02293c20 = a;
    return (int)func_ov004_02200b60(1, (TaskFunc)func_ov004_021f70ec, 0, 0x78);
}
