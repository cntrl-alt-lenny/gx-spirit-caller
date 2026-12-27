#include <nitro/types.h>

void *__memrchr(u8 *data, s32 value, s32 length) {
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
