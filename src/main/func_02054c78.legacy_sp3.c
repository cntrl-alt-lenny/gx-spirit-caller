#include <nitro/mi.h>

extern int func_02054ea8(int a, int b);

int func_02054c78(int a0, int a1, int a2, void *dst, int *countPtr) {
    MI_CpuFill8(dst, 0, *countPtr);
    return func_02054ea8(0, -1);
}
