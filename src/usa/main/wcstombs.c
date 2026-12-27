/* The existing void definition discards the callback result; this caller uses r0. */
#include <runtime/string.h>

extern int wctomb(int a, int b);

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
        count = wctomb((int)out, *src++);
        if (used + count > size) {
            break;
        }
        strncpy(dst + used, out, count);
        used += count;
    } while (used <= size);
    return used;
}
