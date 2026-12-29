/* The first word of each copied pair is relative to the start of the file. */
#include "../game/object_model.h"
#include "../game/object3d.h"
#include <nitro/mi.h>

int Object3d_CopyDisplayLists(DisplayList *dst, const void *src, void *fileBase, unsigned count) {
    unsigned i;

    MIi_CpuCopyFast(src, dst, count * sizeof(*dst));
    for (i = 0; i < count; i++) {
        dst[i].commands = (u32 *)((char *)fileBase + dst[i].commandOffset);
    }
    return 1;
}
