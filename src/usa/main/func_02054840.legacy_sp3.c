#include <runtime/stdio.h>

extern const char data_020ffaec[];

void func_02054840(const unsigned char *src, char *dst) {
    unsigned int i = 0;
    unsigned int offset = 0;
    do {
        sprintf(dst + offset, data_020ffaec, src[i]);
        i++;
        offset += 2;
    } while (i < 16);
}
