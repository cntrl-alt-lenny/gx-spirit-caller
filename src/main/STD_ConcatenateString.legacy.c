/* Appends `src` to the string `dst`; returns `dst`. */
#include <nitro/std.h>
#include <runtime/string_size.h>

char *STD_ConcatenateString(char *dst, const char *src) {
    int len = Strlen(dst);

    STD_CopyString(dst + len, src);
    return dst;
}
