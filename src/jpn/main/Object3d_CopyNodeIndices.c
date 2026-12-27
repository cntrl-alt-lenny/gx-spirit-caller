#include <nitro/mi.h>

int Object3d_CopyNodeIndices(int dst, int src, int count) {
    MIi_CpuCopyFast(src, dst, count << 2);
    return 1;
}
