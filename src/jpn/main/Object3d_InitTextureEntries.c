#include "../game/object3d.h"
#include <nitro/mi.h>

/* Copies the texture table of a model file that starts at base. The textures have no place in video
 * memory yet. */
int Object3d_InitTextureEntries(ModelTexture *dst, FileTexture *src, int base,
    unsigned int count) {
    unsigned int i;

    for (i = 0; i < count; i++) {
        Fill32(0, &dst[i], sizeof(ModelTexture));
        dst[i].format = src[i].format;
        dst[i].width = src[i].width;
        dst[i].height = src[i].height;
        dst[i].pixels = (const void *)(base + src[i].pixelOffset);
        dst[i].pixelBytes = src[i].pixelBytes;
        dst[i].extra = (const void *)(base + src[i].extraOffset);
        dst[i].extraBytes = src[i].extraBytes;
        dst[i].address = -1;
        dst[i].opaque = src[i].opaque;
    }
    return 1;
}
