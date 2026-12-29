#include "../game/texture_vram.h"
#include "../game/object3d.h"

VramBlock *TextureVram_FindReusablePalette(ModelPalette *query) {
    VramBlock *node;
    int skip;

    for (node = gTextureVram.palettes; node != 0; node = node->next) {
        skip = node->notShared;
        if (skip == 0) {
            if (node->source == query->colours) {
                return node;
            }
            /* The original tests the same flag again. This branch is unreachable. */
            if (skip != 0) {
                if (query->address == node->address) {
                    return node;
                }
            }
        }
    }
    return 0;
}
