#include <nitro/mi.h>

extern int func_02054e34(int a, int b);

int func_02054c04(int a0, int a1, int a2, void *dst, int *countPtr) {
    MI_CpuFill8(dst, 0, *countPtr);
    return func_02054e34(0, -1);
}
