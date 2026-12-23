#pragma thumb on
#include "ov004_aoss.h"
/* memset. */
extern void func_020945f4(void *dst, u8 value, u32 n);
void func_ov004_021dbe5c(void *p, int value, int n) {
    func_020945f4(p, value, n);
}
