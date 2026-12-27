#include <nitro/mi.h>

extern void *func_02031fa8(void *a, int b);
extern void func_02032294(void *head);

void *func_02031fd4(void *a0, int a1) {
    void *r = func_02031fa8(a0, a1);

    if (r == 0) {
        func_02032294(a0);
        r = func_02031fa8(a0, a1);
        if (r == 0) {
            goto ret;
        }
    }
    MI_CpuFill8(r, 0, a1);
ret:
    return r;
}
