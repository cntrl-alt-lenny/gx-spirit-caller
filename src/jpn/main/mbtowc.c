#include "../game/runtime_string.h"
#include "../game/multibyte_functions.h"

int mbtowc(unsigned short *dst, const char *src, unsigned int length) {
    return gMultibyteState.functions->toWide(dst, src, length);
}
