extern unsigned char *data_021a9844;
extern struct { int stride,count; } data_021a9848;
extern void func_02094688(const void *src, void *dst, unsigned int size);
extern int func_020a5940(int id);
unsigned char *func_020a59a0(unsigned char *a, int id) {
 unsigned char n;
 int i;
 int off;
 if (data_021a9844 == 0) return 0;
 n = a[2];
 if (n > data_021a9848.count) return 0;
 i = id - 1;
 off = i << 5;
 func_02094688(a + 3, data_021a9844 + off + n*data_021a9848.stride, data_021a9848.stride);
 *(unsigned int *)(data_021a9844 + 0x1e0 + i*4) |= 1 << n;
 if (func_020a5940(id)) return data_021a9844 + off;
 return 0;
}
