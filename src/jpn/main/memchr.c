#include <nitro/types.h>

void *memchr(const void *buffer, s32 value, s32 size) {
    const u8 *data = buffer;
    u8 target = (u8)value;
    while (size != 0) {
        u8 c = *data++;
        if (c == target) {
            return (void *)(data - 1);
        }
        size--;
    }
    return NULL;
}
