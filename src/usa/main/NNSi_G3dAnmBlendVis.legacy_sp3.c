#include "../game/library_objects.h"

int NNSi_G3dAnmBlendVis(unsigned int *out, G3dAnmObj *node, int index) {
    unsigned int value;
    int result = 0;
    *out = 0;
    do {
        unsigned int flags = node->map[index];
        if (flags & 0x100) {
            node->visibility(&value, node, flags & 0xff);
            *out |= value;
            result = 1;
        }
        node = node->next;
    } while (node != 0);
    return result;
}
