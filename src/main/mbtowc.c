#include "game/multibyte_functions.h"

int mbtowc(unsigned short *dst, const char *src, unsigned int length) {
    return data_02102958.functions->toWide(dst, src, length);
}
