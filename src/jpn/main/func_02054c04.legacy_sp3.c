#include <nitro/mi.h>

extern int Gs_CheckSocketResult(int result, int fallback);

int func_02054c04(int a0, int a1, int a2, void *dst, int *countPtr) {
    MI_CpuFill8(dst, 0, *countPtr);
    return Gs_CheckSocketResult(0, -1);
}
