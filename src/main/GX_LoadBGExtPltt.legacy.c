#include <nitro/mi.h>
#include <nitro/mi_dma.h>

extern int data_0210249c;
extern int data_021a632c;
extern int data_021a6330;

void GX_LoadBGExtPltt(void *a, int b, int n) {
    int base0 = data_021a6330;
    int base1 = data_021a632c;
    char *dst = ((char *)base0 + b) - base1;
    int handle = data_0210249c;
    if (handle != -1) {
        MI_DmaCopy32Async(handle, a, dst, n, 0, 0);
    } else {
        Copy32(a, dst, n);
    }
}
