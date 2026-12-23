/* GXS_LoadOBJ: copy to the sprite tiles of the sub screen, by DMA if there is more than 0x30
 * bytes. GX_LoadOBJ is the same for the main screen. */
#include <nitro/mi.h>

typedef unsigned int u32;

extern int data_0210249c;

#define DMA_COPY(src, dst, len) \
    if (data_0210249c != -1 && (len) > 0x30) { \
        MI_DmaCopy32(data_0210249c, src, dst, len); \
    } else { \
        Copy32(src, dst, len); \
    }

static inline void *GetPtr(void) {
    return (void *)0x6600000;
}

static inline void Load(void *src, u32 off, u32 len) {
    char *p = (char *)GetPtr();
    DMA_COPY(src, p + off, len);
}

void GXS_LoadOBJ(void *src, int off, u32 len) {
    Load(src, off, len);
}
