#include <nitro/mi.h>

int Object3d_CopyMaterials(int dst, int src, int count) {
    MIi_CpuCopyFast(src, dst, count * 0x58);
    return 1;
}
