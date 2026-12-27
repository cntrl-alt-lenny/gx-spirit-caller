#include <nitro/mi.h>

typedef struct {
    int offset;
    int size;
} FilePalette;

typedef struct {
    int data;
    int size;
    int address;
} Palette;

int Object3d_InitPaletteEntries(Palette *dest, FilePalette *src, int base, unsigned int count) {
    unsigned int i;

    for (i = 0; i < count; i++) {
        Fill32(0, dest, 0xc);
        dest->data = base + src[i].offset;
        dest->size = src[i].size;
        dest->address = -1;
        dest++;
    }
    return 1;
}
