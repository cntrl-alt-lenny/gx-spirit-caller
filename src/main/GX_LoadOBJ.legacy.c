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
    return (void *)0x6400000;
}

static inline void Load(void *src, u32 off, u32 len) {
    char *p = (char *)GetPtr();
    DMA_COPY(src, p + off, len);
}

void GX_LoadOBJ(void *src, int off, u32 len) {
    Load(src, off, len);
}
