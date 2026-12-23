#include <nitro/os_time.h>

extern char data_020ffaf8;
extern char data_020ffb18;
extern int       func_02093100(void);
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern int        _ll_udiv(int lo, int hi, unsigned int c, int d);

int func_02054b28(int *out) {
    long long v;
    int result;

    if (func_02093100() != 1) {
        func_020a6c60(&data_020ffaf8, &data_020ffb18, 0, 0x667);
    }

    v = OS_GetTick();
    v <<= 6;
    result = _ll_udiv((int)v, (int)(v >> 32), 0x01ff6210, 0);

    if (out != 0) {
        *out = result;
    }
    return result;
}
