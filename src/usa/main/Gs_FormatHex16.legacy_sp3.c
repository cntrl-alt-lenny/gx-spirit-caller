#include "../game/gs_encoding.h"
#include "../game/network_text.h"

#include <runtime/stdio.h>

void Gs_FormatHex16(const unsigned char *src, char *dst) {
    unsigned int i = 0;
    unsigned int offset = 0;
    do {
        sprintf(dst + offset, gGsHexByteFormat, src[i]);
        i++;
        offset += 2;
    } while (i < 16);
}
