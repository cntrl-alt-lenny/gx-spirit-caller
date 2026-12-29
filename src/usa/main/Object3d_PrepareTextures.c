#include "../game/object3d.h"

extern VramBlock *TextureVram_FindReusableTexture(ModelTexture *query);
extern VramBlock *TextureVram_FindReusablePalette(ModelPalette *query);
extern int TextureVram_AcquireBlock(void *item, VramBlock *node, int kind, int locked, int notShared);
extern int TextureVram_QueueUpload(void *item, Object3d *object, int kind, int useExistingAddress);

int Object3d_PrepareTextures(Object3d *object) {
    int i;
    ModelTexture *item;

    if (object == 0) {
        return 0;
    }
    item = object->model.textures;
    if (item == 0) {
        return 0;
    }
    for (i = 0; i < object->model.textureCount; i++, item++) {
        if (item->pixels != 0 && !(object->textureSkipMask & (1 << i))) {
            VramBlock *block = TextureVram_FindReusableTexture(item);

            if (block != 0) {
                if (!TextureVram_AcquireBlock(item, block, VRAM_KIND_TEXTURE, 0, 0)) {
                    return 0;
                }
            } else {
                if (!TextureVram_QueueUpload(item, object, VRAM_KIND_TEXTURE, 0)) {
                    return 0;
                }
            }
        }
    }
    {
        ModelPalette *palette = object->model.palettes;

        if (palette != 0) {
            int j;

            for (j = 0; j < object->model.paletteCount; j++, palette++) {
                if (palette->colours != 0 && !(object->paletteSkipMask & (1 << j))) {
                    VramBlock *block = TextureVram_FindReusablePalette(palette);

                    if (block != 0) {
                        if (!TextureVram_AcquireBlock(palette, block, VRAM_KIND_PALETTE, 0, 0)) {
                            return 0;
                        }
                    } else {
                        if (!TextureVram_QueueUpload(palette, object, VRAM_KIND_PALETTE, 0)) {
                            return 0;
                        }
                    }
                }
            }
        }
    }
    return 1;
}
