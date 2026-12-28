#include "../game/object3d.h"
#include <nitro/mi.h>

int Object3d_InitPaletteEntries(ModelPalette *dest, FilePalette *src, int base,
    unsigned int count) {
    unsigned int i;

    for (i = 0; i < count; i++) {
        Fill32(0, dest, sizeof(ModelPalette));
        dest->colours = (u16 *)(base + src[i].offset);
        dest->size = src[i].size;
        dest->address = -1;
        dest++;
    }
    return 1;
}
