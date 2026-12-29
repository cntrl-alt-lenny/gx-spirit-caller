#include "../game/object3d.h"

/* A value cast changes the loads in the gap search. */
#define PIXEL_BYTES(texture) (*(u32 *)&(texture)->pixelBytes)

/* Return the first gap large enough for the pixels, or 0x80000 on failure. */
unsigned int TextureVram_FindTextureSpace(ModelTexture *texture) {
    TextureVram *vram = &gTextureVram;
    VramBlock *node;
    VramBlock *next;
    unsigned int start;
    unsigned int i;

    if (texture->format == TEXTURE_FORMAT_COMPRESSED) {
        node = vram->compressed;
        if (node == 0) {
            start = vram->compressedRange.start;
            if (PIXEL_BYTES(texture) <= vram->compressedRange.end - start) {
                return start;
            }
            return 0x80000;
        }
        start = vram->compressedRange.start;
        if (PIXEL_BYTES(texture) <= node->address - start) {
            return start;
        }
        {
            next = node->next;
            while (next != 0) {
                start = node->address + node->size;
                if (PIXEL_BYTES(texture) <= next->address - start) {
                    return start;
                }
                node = next;
                next = next->next;
            }
        }
        start = node->address + node->size;
        if (PIXEL_BYTES(texture) <= vram->compressedRange.end - start) {
            return start;
        }
    } else {
        for (i = 0; i < vram->rangeCount; i++) {
            node = vram->textures[i];
            if (node == 0) {
                start = vram->ranges[i].start;
                if (PIXEL_BYTES(texture) <= vram->ranges[i].end - start) {
                    return start;
                }
            } else {
                start = vram->ranges[i].start;
                if (PIXEL_BYTES(texture) <= node->address - start) {
                    return start;
                }
                {
                    next = node->next;
                    while (next != 0) {
                        start = node->address + node->size;
                        if (PIXEL_BYTES(texture) <= next->address - start) {
                            return start;
                        }
                        node = next;
                        next = next->next;
                    }
                }
                start = node->address + node->size;
                if (PIXEL_BYTES(texture) <= vram->ranges[i].end - start) {
                    return start;
                }
            }
        }
    }
    return 0x80000;
}
