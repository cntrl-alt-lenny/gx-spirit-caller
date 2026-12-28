#include "../game/object3d.h"

/* The block at the address of this palette, or 0. */
VramBlock *TextureVram_FindPaletteByAddress(ModelPalette *palette) {
    VramBlock *block = gTextureVram.palettes;
    u32 address;

    if (block != 0) {
        address = palette->address;
        do {
            if (address == block->address) {
                return block;
            }
            block = block->next;
        } while (block != 0);
    }
    return 0;
}
