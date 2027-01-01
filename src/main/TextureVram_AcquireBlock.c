#include "game/texture_vram.h"
#include <nitro/mi.h>

#include "game/object3d.h"

extern void TextureVram_FatalErrorStub(void);

static inline int findRange(TextureVram *vram, ModelTexture *texture) {
    u32 i;
    int found = -1;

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
    return found;
}

static inline VramBlock *findSlot(VramBlock *pool) {
    int i;

    for (i = 0; i < 64; i++) {
        if (pool[i].used == 0) {
            return &pool[i];
        }
    }
    return 0;
}

/* Counts one more user of a block of video memory. With `node` the item (a texture or a palette,
 * by `kind`) takes that block's address; without, a new block is made for the item's address and
 * put into its list by address. Returns 0 when no block is free or the kind is unknown. */
int TextureVram_AcquireBlock(void *item, VramBlock *node, int kind, int locked, int notShared) {
    ModelTexture *texture = 0;
    TextureVram *vram = &gTextureVram;
    ModelPalette *palette = 0;
    VramBlock *pool;
    VramBlock **head;
    const void *source;
    u32 address, size;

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
    if (node != 0) {
        if (texture != 0) {
            texture->address = node->address;
        } else {
            palette->address = node->address;
        }
    } else {
        if (texture != 0) {
            if (texture->format == TEXTURE_FORMAT_COMPRESSED) {
                pool = vram->blocks[3];
                head = &vram->compressed;
            } else {
                int found = findRange(vram, texture);

                pool = vram->blocks[found];
                head = &vram->textures[found];
            }
            source = texture->pixels;
            address = texture->address;
            size = texture->pixelBytes;
        } else if (palette != 0) {
            size = palette->size;
            source = palette->colours;
            address = palette->address;
            pool = vram->blocks[4];
            head = &vram->palettes;
            if (size < 16) {
                size = 16;
            }
        }
        node = findSlot(pool);
        if (node == 0) {
            return 0;
        }
        Fill32(0, node, sizeof(*node));
        node->source = source;
        node->used = 1;
        node->address = address;
        node->size = size;
        node->locked = locked;
        node->notShared = notShared;
        if (*head == 0) {
            *head = node;
        }
        if (node->address < (*head)->address) {
            (*head)->prev = node;
            node->next = *head;
            *head = node;
        } else {
            TextureVram_InsertByAddress(node, *head);
        }
    }
    node->users++;
    return 1;
}
