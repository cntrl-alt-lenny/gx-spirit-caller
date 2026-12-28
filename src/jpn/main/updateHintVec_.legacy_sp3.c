typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#include "../game/library_objects.h"

void updateHintVec_(u32 *bits, G3dAnmObj *n) {
    if (n == 0) {
        return;
    }
    do {
        int i;

        for (i = 0; i < n->count; i++) {
            if (n->map[i] & 0x100) {
                bits[i >> 5] |= 1 << (i & 0x1f);
            }
        }
        n = n->next;
    } while (n != 0);
}
