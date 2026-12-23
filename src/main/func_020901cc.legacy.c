typedef unsigned int u32;
typedef unsigned char u8;

extern u32 data_021a633c;
extern u32 data_021a634c;
extern u32 data_021a6350;
extern int data_0210249c;
extern void Copy32(const void *src, void *dst, u32 size);
extern void func_02093e38(int handle, const void *src, void *dst, u32 size, void *callback, void *arg);
extern void func_02094030(int handle, const void *src, void *dst, u32 size);

static inline void copySync(int handle, const void *src, void *dst, u32 size) {
    if (handle != -1 && size > 0x30) {
        func_02094030(handle, src, dst, size);
    } else {
        Copy32(src, dst, size);
    }
}

static inline void copyAsync(int handle, const void *src, void *dst, u32 size) {
    if (handle != -1) {
        func_02093e38(handle, src, dst, size, 0, 0);
    } else {
        Copy32(src, dst, size);
    }
}

void func_020901cc(const void *src, u32 offset, u32 size) {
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
        copySync(data_0210249c, src, dst, n);
        copyAsync(data_0210249c, (const u8 *)src + n, dst2, size - n);
        return;
    }
    copyAsync(data_0210249c, src, dst, size);
}
