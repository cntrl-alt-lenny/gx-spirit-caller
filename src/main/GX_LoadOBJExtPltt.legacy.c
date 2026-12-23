#include <nitro/mi.h>
#include <nitro/mi_dma.h>

extern int data_021a6324;
extern int data_0210249c;

void GX_LoadOBJExtPltt(void *a, int b, int n) {
    char *dst = (char *)data_021a6324 + b;
    int handle = data_0210249c;
    if (handle != -1) {
        MI_DmaCopy32Async(handle, a, dst, n, 0, 0);
    } else {
        Copy32(a, dst, n);
    }
}
