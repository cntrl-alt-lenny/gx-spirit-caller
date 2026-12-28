#include "../game/object3d.h"

/* Gives up the video memory of all textures and palettes of an object, except those that never went
 * there. A block stays while another object uses it, or if it is locked. */
int Object3d_ReleaseTextures(Object3d *object) {
    if (object == 0) {
        return 0;
    }
    if (object->model.textures != 0) {
        int i = 0;

        if (object->model.textureCount > 0) {
            ModelTexture *texture = object->model.textures;

            do {
                if (texture->pixels != 0 && !(object->textureSkipMask & (1 << i))) {
                    VramBlock *block = TextureVram_FindTextureBySource(texture);

                    if (block != 0) {
                        TextureVram_ReleaseBlock(texture, block, VRAM_KIND_TEXTURE);
                    }
                }
                i++;
                texture++;
            } while (i < object->model.textureCount);
        }
    }
    if (object->model.palettes != 0) {
        ModelPalette *palette = object->model.palettes;
        int i = 0;

        if (object->model.paletteCount > 0) {
            do {
                if (palette->colours != 0 && !(object->paletteSkipMask & (1 << i))) {
                    VramBlock *block = TextureVram_FindPaletteBySource(palette);

                    if (block != 0) {
                        TextureVram_ReleaseBlock(palette, block, VRAM_KIND_PALETTE);
                    }
                }
                i++;
                palette++;
            } while (i < object->model.paletteCount);
        }
    }
    return 1;
}
