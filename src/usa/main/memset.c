#include "../game/runtime_string.h"

void *memset(void *dst, int value, int size) {
    Runtime_FillBytes(dst, value, size);
    return dst;
}
