#include "../game/object_model.h"
#include <nitro/mi.h>

int Object3d_CopyMaterials(void *dst, const void *src, int count) {
    MIi_CpuCopyFast(src, dst, count * 0x58);
    return 1;
}
