#include "../game/object3d.h"

/* The block that holds the colours of this palette, or 0. */
VramBlock *TextureVram_FindPaletteBySource(ModelPalette *palette) {
    VramBlock *block = gTextureVram.palettes;

    if (block != 0) {
        const void *source = palette->colours;

        do {
            if (block->source == source) {
                return block;
            }
            block = block->next;
        } while (block != 0);
    }
    return 0;
}
