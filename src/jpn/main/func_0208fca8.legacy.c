typedef unsigned int u32;

extern int data_021023bc;
extern void func_02093f3c(int handle, void *src, void *dst, u32 len);
extern void Copy32(void *src, void *dst, u32 len);

#define DMA_COPY(src, dst, len) \
    if (data_021023bc != -1 && (len) > 0x30) { \
        func_02093f3c(data_021023bc, src, dst, len); \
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

void func_0208fca8(void *src, int off, u32 len) {
    Load(src, off, len);
}
