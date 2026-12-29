#pragma thumb on
#include "ov004_aoss.h"

extern void MI_CpuCopyBytes(const void *src, void *dst, u32 n);

/* memcpy. */
void Ov004_AossMemcpy(void *dst, const void *src, int n) {
    MI_CpuCopyBytes(src, dst, n);
}
