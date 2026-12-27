/* The first word of each copied pair is relative to the start of the file. */
#include <nitro/mi.h>

struct E8 {
    int address;
    int hi;
};

int Object3d_CopyDisplayLists(struct E8 *dst, int src, int fileBase, unsigned count) {
    unsigned i;

    MIi_CpuCopyFast(src, dst, count * 8);
    for (i = 0; i < count; i++) {
        int address = fileBase;

        address += dst[i].address;
        dst[i].address = address;
    }
    return 1;
}
