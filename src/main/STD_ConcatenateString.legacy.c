/* STD_ConcatenateString: append at the NUL — STD_CopyString(a0 + strlen(a0), a1); return a0.
 * Legacy 1.2/sp2p3. */
#include <nitro/std.h>
#include <runtime/string_size.h>

char *STD_ConcatenateString(char *dst, const char *src) {
    int len = Strlen(dst);

    STD_CopyString(dst + len, src);
    return dst;
}
