#include <nitro/mi.h>
#include <nitro/mi_dma.h>

extern unsigned char *gGxTexPlttLoadAddress;
extern int gGxDmaChannel;

void GX_LoadTexPltt(const void *source, unsigned int offset, unsigned int size) {
    unsigned char *destination = gGxTexPlttLoadAddress + offset;
    int channel = gGxDmaChannel;
    if (channel != -1) {
        MI_DmaCopy32Async(channel, source, destination, size, 0, 0);
    } else {
        Copy32(source, destination, size);
    }
}
