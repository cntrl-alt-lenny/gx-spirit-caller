#include <nitro/mi.h>
#include <nitro/mi_dma.h>

typedef unsigned int u32;
typedef unsigned char u8;

extern u32 gGxLoadTexFirstAddr;
extern u32 gGxLoadTexSecondAddress;
extern u32 gGxTexFirstBlockSize;
extern int gGxDmaChannel;

static inline void copySync(int handle, const void *src, void *dst, u32 size) {
    if (handle != -1 && size > 0x30) {
        MI_DmaCopy32(handle, src, dst, size);
    } else {
        Copy32(src, dst, size);
    }
}

static inline void copyAsync(int handle, const void *src, void *dst, u32 size) {
    if (handle != -1) {
        MI_DmaCopy32Async(handle, src, dst, size, 0, 0);
    } else {
        Copy32(src, dst, size);
    }
}

void GX_LoadTex(const void *src, u32 offset, u32 size) {
    void *dst;

    if (gGxLoadTexSecondAddress == 0) {
        dst = (void *)(gGxLoadTexFirstAddr + offset);
    } else if (offset + size < gGxTexFirstBlockSize) {
        dst = (void *)(gGxLoadTexFirstAddr + offset);
    } else if (offset >= gGxTexFirstBlockSize) {
        dst = (void *)(gGxLoadTexSecondAddress + offset - gGxTexFirstBlockSize);
    } else {
        void *dst2;
        u32 n = gGxTexFirstBlockSize - offset;
        dst = (void *)(gGxLoadTexFirstAddr + offset);
        dst2 = (void *)gGxLoadTexSecondAddress;
        copySync(gGxDmaChannel, src, dst, n);
        copyAsync(gGxDmaChannel, (const u8 *)src + n, dst2, size - n);
        return;
    }
    copyAsync(gGxDmaChannel, src, dst, size);
}
