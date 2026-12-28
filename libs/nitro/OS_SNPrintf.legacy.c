#include <nitro/types.h>

extern int Os_FormatTextToBuffer(char *dst, u32 size, const char *format, char *args);

/* Writes formatted text of at most size bytes to dst; returns the length of the whole text. */
int OS_SNPrintf(char *dst, u32 size, const char *format, ...) {
    char *args = (char *)((u32)&format & ~3) + 4;

    return Os_FormatTextToBuffer(dst, size, format, args);
}
