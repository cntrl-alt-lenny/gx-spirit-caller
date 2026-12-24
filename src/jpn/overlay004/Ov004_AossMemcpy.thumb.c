#pragma thumb on
#include "ov004_aoss.h"

extern void func_02094688(const void *src, void *dst, u32 n);

/* memcpy. */
void Ov004_AossMemcpy(void *dst, const void *src, int n) {
    func_02094688(src, dst, n);
}
