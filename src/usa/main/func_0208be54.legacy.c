typedef unsigned short u16;
typedef long long s64;

extern int func_0208bd88(void);

int func_0208be54(int x)
{
    if (x > 0) {
        *(volatile u16 *)0x040002b0 = 1;
        *(volatile s64 *)0x040002b8 = (s64)x << 32;
        return func_0208bd88();
    }
    return 0;
}
