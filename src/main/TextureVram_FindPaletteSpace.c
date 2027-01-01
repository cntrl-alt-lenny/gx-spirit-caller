#include "game/object3d.h"

unsigned int TextureVram_FindPaletteSpace(ModelPalette *palette) {
    TextureVram *vram;
    VramBlock *node;
    VramBlock *next;
    unsigned int start;
    unsigned int size;

    node = gTextureVram.palettes;
    vram = &gTextureVram;
    if (node == 0) {
        return vram->paletteRange.start;
    }
    start = vram->paletteRange.start;
    size = palette->size;
    if (size > node->address - start) {
        next = node->next;
        while (next != 0) {
            start = node->address + node->size;
            if (size <= next->address - start) {
                goto alignAddress;
            }
            node = next;
            next = next->next;
        }
        start = node->address + node->size;
        if (size > vram->paletteRange.end - start) {
            return 0x80000;
        }
    }
alignAddress:
    if (start & 0xf) {
        start = (start + 0xe) & ~0xf;
    }
    return start;
}
