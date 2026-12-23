#include <nitro/types.h>

extern int func_0209153c(char *dst, const char *format, char *args);

/* Writes formatted text to dst without a limit; returns its length. */
int OS_SPrintf(char *dst, const char *format, ...) {
    char *args = (char *)((u32)&format & ~3) + 4;

    return func_0209153c(dst, format, args);
}
