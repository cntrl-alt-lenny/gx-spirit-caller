/* G2d_CopyMainSpriteAttributes: copies `size` bytes to an offset in the memory of the sprites. */
#include <nitro/mi.h>

#define OAM 0x07000000

void G2d_CopyMainSpriteAttributes(const void *src, int offset, unsigned int size) {
    MIi_CpuCopy16(src, (void *)(OAM + offset), size);
}
