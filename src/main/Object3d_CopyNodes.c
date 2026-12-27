#include <nitro/mi.h>

int Object3d_CopyNodes(int dst, int src, int count) {
    MIi_CpuCopyFast(src, dst, count * 0x68);
    return 1;
}
