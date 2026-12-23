#include <nitro/mi.h>
#include <nitro/mi_dma.h>

extern int data_0210249c;

void GXS_LoadBGExtPltt(void *a, int b, int n) {
    int handle = data_0210249c;
    if (handle != -1) {
        MI_DmaCopy32Async(handle, a, (char *)(b + 0x06898000), n, 0, 0);
    } else {
        Copy32(a, (char *)(b + 0x06898000), n);
    }
}
