/* G2d_CopySubSpriteAttributes: copy sprites to the sprite memory of the sub screen. */
#include <nitro/mi.h>

#define SUB_OAM 0x07000400

void G2d_CopySubSpriteAttributes(const void *src, unsigned int offset, unsigned int size) {
    MIi_CpuCopy16(src, (void *)(SUB_OAM + offset), size);
}
