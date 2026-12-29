#include "../game/runtime_string.h"

unsigned short *wcscpy(unsigned short *dst, const unsigned short *src) {
    unsigned short *p = dst;
    while ((*p++ = *src++) != 0) {
    }
    return dst;
}
