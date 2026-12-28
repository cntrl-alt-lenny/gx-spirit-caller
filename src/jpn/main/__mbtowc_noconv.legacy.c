#include "../game/multibyte_functions.h"

int __mbtowc_noconv(unsigned short *out, const char *src, unsigned int length) {
    if (src == 0) {
        return 0;
    }
    if (length == 0) {
        return -1;
    }
    if (out != 0) {
        *out = (unsigned char)*src;
    }
    if (*src == 0) {
        return 0;
    }
    return 1;
}
