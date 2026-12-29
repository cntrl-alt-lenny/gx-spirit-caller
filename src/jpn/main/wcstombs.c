#include "../game/runtime_string.h"
#include <runtime/string.h>

#include "../game/multibyte_functions.h"

unsigned int wcstombs(char *dst, const unsigned short *src, unsigned int size) {
    char *out;
    unsigned int used = 0;
    int count;
    int buf;

    if (dst == 0 || src == 0) {
        return 0;
    }
    do {
        if (*src == 0) {
            dst[used] = 0;
            break;
        }
        out = (char *)&buf;
        count = wctomb(out, *src++);
        if (used + count > size) {
            break;
        }
        strncpy(dst + used, out, count);
        used += count;
    } while (used <= size);
    return used;
}
