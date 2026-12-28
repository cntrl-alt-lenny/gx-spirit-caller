#include "../game/object3d.h"

/* The block that holds the texture with these pixels, or 0. */
VramBlock *TextureVram_FindTextureBySource(ModelTexture *texture) {
    TextureVram *vram = &gTextureVram;
    VramBlock *block;
    u32 i;

    /* Compressed textures have their own list outside the address ranges. */
    if (texture->format == TEXTURE_FORMAT_COMPRESSED) {
        for (block = vram->compressed; block != 0; block = block->next) {
            if (block->source == texture->pixels) {
                return block;
            }
        }
    } else {
        for (i = 0; i < vram->rangeCount; i++) {
            for (block = vram->textures[i]; block != 0; block = block->next) {
                if (block->source == texture->pixels) {
                    return block;
                }
            }
        }
    }
    return 0;
}
