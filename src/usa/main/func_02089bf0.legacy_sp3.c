typedef unsigned int u32;
extern unsigned int func_02088f3c(unsigned int idx);
extern void func_02088f20(int idx, int arg);
extern int func_02088f84(u32 idx, void *dst, u32 n, int off);
extern void *func_02089308(void);
extern void *func_02089714(void *self, int size, int param3, int param4, int param5);
extern int func_02089acc(int a, int unused, int b, int c);
extern void func_02094688(const void *src, void *dst, u32 n);
extern void func_02094500(void *dst, int value, u32 n);
extern void func_02092800(void *ptr, u32 n);
extern unsigned char data_021a5724[];

void *func_02089bf0(u32 idx, void *pool, int flag)
{
    char *result;
    u32 size;
    u32 bytes;
    void *ctx;
    int readSize;
    result = (char *)func_02088f3c(idx);
    if (result == 0) {
        if (func_02088f84(idx, data_021a5724, 0x3c, 0) != 0x3c)
            return 0;
        bytes = *(u32 *)(data_021a5724 + 0x38) * 4;
        size = bytes * 2 + 0x3c;
        if (pool == 0)
            return 0;
        if (flag == 0)
            ctx = 0;
        else
            ctx = func_02089308();
        result = func_02089714(pool, size + 0x20, (int)func_02089acc, (int)ctx, idx);
        if (result == 0)
            return 0;
        readSize = func_02088f84(idx, result, bytes + 0x3c, 0);
        if (readSize != bytes + 0x3c)
            return 0;
        func_02094688(result + 0x3c, result + 0x3c + *(u32 *)(result + 0x38) * 4, bytes);
        func_02094500(result + 0x3c, 0, bytes);
        func_02092800(result, size);
        if (flag != 0)
            func_02088f20(idx, (int)result);
    }
    return result;
}



