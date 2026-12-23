#include "ov004_wifi.h"

extern void func_ov004_021e8314(void *task);

int func_ov004_021e8350(void) {
    return (int)func_ov004_02200b60(0, (TaskFunc)func_ov004_021e8314, 0, 0x78);
}
