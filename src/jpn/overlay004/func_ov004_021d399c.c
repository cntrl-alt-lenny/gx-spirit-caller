#include <nitro/types.h>
extern char *func_ov004_021c9c80(int a, int b);
extern char *func_0202c06c(int id);
extern s32 OS_SNPrintf(s8 *buffer, s32 bufsz, const s8 *format, ...);
extern const s8 data_ov004_02209d14[];
extern const s8 data_ov004_02209d20[];

void func_ov004_021d399c(s8 *dst, int n, int value, int a, int b, char *fallback)
{
    char *text = func_ov004_021c9c80(a, b);
    if (value < 0) value = -value;
    if (text != 0) {
        if (value >= 10000) {
            dst[OS_SNPrintf(dst, n - 1, data_ov004_02209d14, text, value)] = 0;
            return;
        }
        dst[OS_SNPrintf(dst, n - 1, data_ov004_02209d20, text)] = 0;
        return;
    }
    if (fallback == 0) fallback = func_0202c06c(0x64d);
    if (fallback == 0) return;
    if (value >= 10000) {
        dst[OS_SNPrintf(dst, n - 1, data_ov004_02209d14, fallback, value)] = 0;
        return;
    }
    dst[OS_SNPrintf(dst, n - 1, data_ov004_02209d20, fallback)] = 0;
}
