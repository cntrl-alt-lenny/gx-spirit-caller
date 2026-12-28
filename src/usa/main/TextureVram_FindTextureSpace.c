#include "../game/object3d.h"

/* Keeping the byte count unsigned in the input record preserves the gap comparisons. */
typedef struct {
    s8 format;
    char pad01[11];
    u32 pixelBytes;
} TextureSize;

/* Return the first gap large enough for the pixels, or 0x80000 on failure. */
unsigned int TextureVram_FindTextureSpace(TextureSize *texture) {
    TextureVram *vram = &gTextureVram;
    VramBlock *node;
    VramBlock *next;
    unsigned int start;
    unsigned int i;

    if (texture->format == TEXTURE_FORMAT_COMPRESSED) {
        node = vram->compressed;
        if (node == 0) {
            start = vram->compressedRange.start;
            if (texture->pixelBytes <= vram->compressedRange.end - start) {
                return start;
            }
            return 0x80000;
        }
        start = vram->compressedRange.start;
        if (texture->pixelBytes <= node->address - start) {
            return start;
        }
        {
            next = node->next;
            while (next != 0) {
                start = node->address + node->size;
                if (texture->pixelBytes <= next->address - start) {
                    return start;
                }
                node = next;
                next = next->next;
            }
        }
        start = node->address + node->size;
        if (texture->pixelBytes <= vram->compressedRange.end - start) {
            return start;
        }
    } else {
        for (i = 0; i < vram->rangeCount; i++) {
            node = vram->textures[i];
            if (node == 0) {
                start = vram->ranges[i].start;
                if (texture->pixelBytes <= vram->ranges[i].end - start) {
                    return start;
                }
            } else {
                start = vram->ranges[i].start;
                if (texture->pixelBytes <= node->address - start) {
                    return start;
                }
                {
                    next = node->next;
                    while (next != 0) {
                        start = node->address + node->size;
                        if (texture->pixelBytes <= next->address - start) {
                            return start;
                        }
                        node = next;
                        next = next->next;
                    }
                }
                start = node->address + node->size;
                if (texture->pixelBytes <= vram->ranges[i].end - start) {
                    return start;
                }
            }
        }
    }
    return 0x80000;
}
