#include "../game/object_model.h"
#include <nitro/mi.h>

int Object3d_CopyNodeIndices(void *dst, const void *src, int count) {
    MIi_CpuCopyFast(src, dst, count << 2);
    return 1;
}
