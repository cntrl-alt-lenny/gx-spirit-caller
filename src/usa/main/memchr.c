#include <nitro/types.h>

void *memchr(u8 *data, s32 value, s32 size) {
    u8 target = (u8)value;
    while (size != 0) {
        u8 c = *data++;
        if (c == target) {
            return data - 1;
        }
        size--;
    }
    return NULL;
}
