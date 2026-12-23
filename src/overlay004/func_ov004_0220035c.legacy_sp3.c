typedef struct Pool {
    char pad0[0x800];
    void *entries[1];
} Pool;

extern Pool *data_ov004_02293cb0;
extern void *func_ov004_021fe914(void *p);
extern void Copy32(const void *src, void *dst, int size);

void *func_ov004_0220035c(int index, const void *src) {
    void *dst = func_ov004_021fe914(data_ov004_02293cb0->entries[index]);
    Copy32(src, dst, 8);
    return dst;
}
