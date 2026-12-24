#include <nitro/os_time.h>

extern char data_020ffbd8;
extern char data_020ffbf8;
extern int        func_020931e8(void);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern int        _ll_udiv(int lo, int hi, unsigned int c, int d);

int Gs_GetMilliseconds(void) {
    long long v;

    if (func_020931e8() != 1) {
        Assert_Fail(&data_020ffbd8, &data_020ffbf8, 0, 0x109);
    }

    v = OS_GetTick();
    v <<= 6;
    return _ll_udiv((int)v, (int)(v >> 32), 0x82ea, 0);
}
