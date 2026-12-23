#pragma thumb on
#include "ov004_aoss.h"
/* memset. */
extern void func_02094500(void *dst, u8 value, u32 n);
void func_ov004_021dbc48(void *p, int value, int n) {
    func_02094500(p, value, n);
}
