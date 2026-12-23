typedef unsigned int u32;
typedef unsigned char u8;

extern u32 data_021a625c;
extern u32 data_021a626c;
extern u32 data_021a6270;
extern int data_021023bc;
extern void Copy32(const void *src, void *dst, u32 size);
extern void func_02093d44(int handle, const void *src, void *dst, u32 size, void *callback, void *arg);
extern void func_02093f3c(int handle, const void *src, void *dst, u32 size);

static inline void copySync(int handle, const void *src, void *dst, u32 size) {
    if (handle != -1 && size > 0x30) {
        func_02093f3c(handle, src, dst, size);
    } else {
        Copy32(src, dst, size);
    }
}

static inline void copyAsync(int handle, const void *src, void *dst, u32 size) {
    if (handle != -1) {
        func_02093d44(handle, src, dst, size, 0, 0);
    } else {
        Copy32(src, dst, size);
    }
}

void func_020900e4(const void *src, u32 offset, u32 size) {
    void *dst;

    if (data_021a626c == 0) {
        dst = (void *)(data_021a625c + offset);
    } else if (offset + size < data_021a6270) {
        dst = (void *)(data_021a625c + offset);
    } else if (offset >= data_021a6270) {
        dst = (void *)(data_021a626c + offset - data_021a6270);
    } else {
        void *dst2;
        u32 n = data_021a6270 - offset;
        dst = (void *)(data_021a625c + offset);
        dst2 = (void *)data_021a626c;
        copySync(data_021023bc, src, dst, n);
        copyAsync(data_021023bc, (const u8 *)src + n, dst2, size - n);
        return;
    }
    copyAsync(data_021023bc, src, dst, size);
}
