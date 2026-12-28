#include <nitro/mi.h>

#include "../game/object3d.h"

/* The links at the start of a VramBlock. */
typedef struct list_node {
    struct list_node *prev;
    struct list_node *next;
} list_node_t;

extern int List_Unlink(list_node_t *node);
extern void TextureVram_FatalErrorStub(void);

/* One user less for the block of a texture or palette (`kind`: VRAM_KIND_...). Without users it is
 * freed, unless it is locked. */
int TextureVram_ReleaseBlock(void *item, VramBlock *block, int kind) {
    ModelTexture *texture = 0;
    TextureVram *vram = &gTextureVram;
    ModelPalette *palette = 0;
    VramBlock **head;

    if (item == 0) {
        return 0;
    }
    if (block == 0) {
        return 0;
    }
    if (block->users != 0) {
        block->users--;
    }
    if (block->users != 0) {
        return 1;
    }
    if (block->locked != 0) {
        return 1;
    }
    switch (kind) {
    case VRAM_KIND_TEXTURE:
        texture = item;
        break;
    case VRAM_KIND_PALETTE:
        palette = item;
        break;
    default:
        return 0;
    }
    if (texture != 0) {
        if (texture->format == TEXTURE_FORMAT_COMPRESSED) {
            head = &vram->compressed;
        } else {
            int found = -1;
            u32 i;

            for (i = 0; i < vram->rangeCount; i++) {
                if (texture->address >= vram->ranges[i].start &&
                    texture->address + texture->pixelBytes <= vram->ranges[i].end) {
                    found = i;
                    break;
                }
            }
            if (found < 0) {
                TextureVram_FatalErrorStub();
                for (;;) {
                }
            }
            head = &vram->textures[found];
        }
    } else if (palette != 0) {
        head = &vram->palettes;
    }
    if (*head == block) {
        *head = block->next;
    }
    List_Unlink((list_node_t *)block);
    Fill32(0, block, sizeof(VramBlock));
    return 1;
}
