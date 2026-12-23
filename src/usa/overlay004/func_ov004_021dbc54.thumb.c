#pragma thumb on
#include "ov004_aoss.h"
/* memcpy. */
extern void func_02094688(const void *src, void *dst, u32 n);
void func_ov004_021dbc54(void *dst, const void *src, int n) {
    func_02094688(src, dst, n);
}
