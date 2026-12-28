/* The first word of each copied pair is relative to the start of the file. */
#include "../game/object3d.h"
#include <nitro/mi.h>

int Object3d_CopyDisplayLists(DisplayList *dst, int src, int fileBase, unsigned count) {
    unsigned i;

    MIi_CpuCopyFast(src, dst, count * 8);
    for (i = 0; i < count; i++) {
        int address = fileBase;

        address += (int)dst[i].commands;
        dst[i].commands = (u32 *)address;
    }
    return 1;
}
