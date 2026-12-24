#include <nitro/mi.h>
#include <nitro/mi_dma.h>

typedef unsigned int u32;
typedef unsigned char u8;

extern u32 data_021a633c;
extern u32 data_021a634c;
extern u32 data_021a6350;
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

    if (data_021a634c == 0) {
        dst = (void *)(data_021a633c + offset);
    } else if (offset + size < data_021a6350) {
        dst = (void *)(data_021a633c + offset);
    } else if (offset >= data_021a6350) {
        dst = (void *)(data_021a634c + offset - data_021a6350);
    } else {
        void *dst2;
        u32 n = data_021a6350 - offset;
        dst = (void *)(data_021a633c + offset);
        dst2 = (void *)data_021a634c;
        copySync(gGxDmaChannel, src, dst, n);
        copyAsync(gGxDmaChannel, (const u8 *)src + n, dst2, size - n);
        return;
    }
    copyAsync(gGxDmaChannel, src, dst, size);
}
