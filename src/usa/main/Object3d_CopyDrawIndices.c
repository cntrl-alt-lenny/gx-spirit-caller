#include "../game/object_model.h"

int Object3d_CopyDrawIndices(unsigned char *dst, const unsigned int *src, unsigned int count) {
    unsigned int i;

    for (i = 0; i < count; i++) {
        dst[i] = (unsigned char)src[i];
    }
    return 1;
}
