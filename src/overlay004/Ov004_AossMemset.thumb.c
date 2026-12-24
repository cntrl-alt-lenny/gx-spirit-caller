#pragma thumb on
#include "ov004_aoss.h"

/* memset. */
void Ov004_AossMemset(void *p, int value, int n) {
    MI_CpuFill8(p, (u8)value, n);
}
