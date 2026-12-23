#include <nitro/mi.h>
#include <nitro/mi_dma.h>

extern unsigned char *data_021a6340;
extern int data_0210249c;
void GX_LoadTexPltt(const void *source, unsigned int offset, unsigned int size) {
    unsigned char *destination = data_021a6340 + offset;
    int channel = data_0210249c;
    if (channel != -1) {
        MI_DmaCopy32Async(channel, source, destination, size, 0, 0);
    } else {
        Copy32(source, destination, size);
    }
}
