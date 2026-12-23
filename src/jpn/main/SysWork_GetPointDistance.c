/* SysWork_GetPointDistance: 2D distance between two points in the system-work block —
 * FX_Sqrt(dx*dx + dy*dy) in NitroSDK Q12 fixed point.
 */

typedef signed int s32;
typedef signed long long s64;
typedef s32 fx32;

#define FX_Mul(v1, v2) (fx32)(((s64)(v1) * (v2) + 0x800LL) >> 12)

extern char *GetSystemWork(void);
extern fx32 func_0208be54(fx32 x);   /* FX_Sqrt */

fx32 SysWork_GetPointDistance(void) {
    char *p = GetSystemWork();
    fx32 dy = *(fx32 *)(p + 0x914) - *(fx32 *)(p + 0x90c);
    fx32 dx = *(fx32 *)(p + 0x910) - *(fx32 *)(p + 0x908);
    return func_0208be54(FX_Mul(dx, dx) + FX_Mul(dy, dy));
}
