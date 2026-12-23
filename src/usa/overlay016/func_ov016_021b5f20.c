#include <nitro/mi.h>

extern void *func_02005d90(int a, int b);

typedef struct {
    unsigned int attr;
    unsigned short tile;
} SpriteEntry;

void func_ov016_021b5f20(int x, int y, int palette, int tile) {
    SpriteEntry entry;
    entry.attr = (((unsigned int)(x - 13) & 0x1ff) << 16) | (((y + 2) & 0xff) | 0x40000000);
    entry.tile = (tile + 0x2dc) | (palette << 10) | 0x5000;
    MIi_CpuCopy16(&entry, func_02005d90(2, 0), 6);
}
