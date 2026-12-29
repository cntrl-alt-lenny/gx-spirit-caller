#include "../game/texture_vram.h"
#include "../game/object3d.h"

VramBlock *TextureVram_FindReusableTexture(ModelTexture *query) {
    TextureVram *table = &gTextureVram;
    VramBlock *node;
    unsigned int i;

    /* Type 5 textures have their own list outside the address ranges. */
    if (query->format == TEXTURE_FORMAT_COMPRESSED) {
        for (node = table->compressed; node != 0; node = node->next) {
            if (node->notShared == 0 && node->source == query->pixels) {
                return node;
            }
        }
    } else {
        for (i = 0; i < table->rangeCount; i++) {
            for (node = table->textures[i]; node != 0; node = node->next) {
                if (node->notShared == 0 && node->source == query->pixels) {
                    return node;
                }
            }
        }
    }
    return 0;
}
