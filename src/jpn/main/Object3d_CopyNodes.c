#include "../game/object_model.h"
#include <nitro/mi.h>

int Object3d_CopyNodes(void *dst, const void *src, int count) {
    MIi_CpuCopyFast(src, dst, count * 0x68);
    return 1;
}
