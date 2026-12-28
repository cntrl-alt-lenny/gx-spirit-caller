#include <nitro/types.h>

void *__memrchr(void *buffer, s32 value, s32 length) {
    u8 *data = buffer;
    u8 target = (u8)value;
    u8 *p = data + length;
    while (length != 0) {
        if (*--p == target) {
            return p;
        }
        length--;
    }
    return NULL;
}
