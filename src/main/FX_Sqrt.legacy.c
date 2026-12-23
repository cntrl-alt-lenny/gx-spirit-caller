typedef unsigned short u16;
typedef long long s64;

extern int FX_GetSqrtResult(void);

int FX_Sqrt(int x)
{
    if (x > 0) {
        *(volatile u16 *)0x040002b0 = 1;
        *(volatile s64 *)0x040002b8 = (s64)x << 32;
        return FX_GetSqrtResult();
    }
    return 0;
}
