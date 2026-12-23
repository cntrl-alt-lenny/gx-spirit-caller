#pragma thumb on
#include "ov004_aoss.h"
/* memset. */
void func_ov004_021dbc48(void *p, int value, int n) {
    MI_CpuFill8(p, (u8)value, n);
}
