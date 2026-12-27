#include <nitro/mi.h>

typedef void *(*alloc_02032074_t)(int size, int align);

extern void *data_0219b1d0;
extern void func_02031f9c(void *obj, alloc_02032074_t alloc, void *q);

void func_02032020(void *p, alloc_02032074_t alloc, void *q) {
    if (p == 0) {
        p = alloc(0x18, 4);
        if (p == 0) return;
        MI_CpuFill8(p, 0, 0x18);
    }
    data_0219b1d0 = p;
    func_02031f9c(p, alloc, q);
}
