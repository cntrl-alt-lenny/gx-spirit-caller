#include <runtime/stdio.h>

extern const char gGsHexByteFormat[];

void Gs_FormatHex16(const unsigned char *src, char *dst) {
    unsigned int i = 0;
    unsigned int offset = 0;
    do {
        sprintf(dst + offset, gGsHexByteFormat, src[i]);
        i++;
        offset += 2;
    } while (i < 16);
}
