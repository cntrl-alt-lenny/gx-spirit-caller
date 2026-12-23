#include <nitro/mi.h>
#include <nitro/mi_dma.h>

extern int data_021a6244;
extern int data_021023bc;

void GX_LoadOBJExtPltt(void *a, int b, int n) {
    char *dst = (char *)data_021a6244 + b;
    int handle = data_021023bc;
    if (handle != -1) {
        MI_DmaCopy32Async(handle, a, dst, n, 0, 0);
    } else {
        Copy32(a, dst, n);
    }
}
