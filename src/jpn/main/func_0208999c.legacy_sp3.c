typedef unsigned int u32;
extern int func_02095cec(char *arr, int idx);
extern int func_02095d6c(void *p);
extern void *func_02089714(void *self, int size, int param3, int param4, int param5);
extern void func_02089a7c(int a0, int a1, int a2, int a3);
extern int func_02088f84(u32 idx, void *dst, u32 n, int off);
extern void func_02092800(void *addr, int len);
extern void func_02095d34(char *param0, int param1, int param2);

int func_0208999c(char *a, u32 b, u32 c, void *d)
{
    u32 size;
    u32 start;
    u32 end;
    u32 count;
    int *row;
    void *buf;
    if (func_02095cec(a, b) != 0) return 1;
    count = func_02095d6c(a);
    row = (int *)(a + (*(int *)(a + 0x38) + b) * 4);

    start = row[15];
    if (b < count - 1) end = row[16];
    else end = *(u32 *)(a + 8);

    size = end - start;
    if (d == 0) return 0;
    buf = func_02089714(d, size + 0x20, (int)func_02089a7c, (int)a, b);
    if (buf == 0) return 0;
    if (size != func_02088f84(c, buf, size, start)) return 0;
    func_02092800(buf, size);
    func_02095d34(a, b, (int)buf);
    return 1;
}




