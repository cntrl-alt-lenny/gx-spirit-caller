#include "../game/runtime_string.h"
#include <runtime/string.h>

unsigned short *wmemcpy(unsigned short *a, const unsigned short *b, int c) {
    return memcpy(a, b, c << 1);
}
