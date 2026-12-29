#include "../game/model_resources.h"
#include <nitro/gx_load.h>

#include "../game/library_objects.h"

/* Copies the textures of a resource to texture VRAM at the addresses of their keys. The index data
 * of the 4x4 compressed textures goes to slot 1 (from 0x20000): at half the texel data's offset
 * within its slot, plus 0x10000 when bit 18 of the address is set. */
void NNS_G3dTexLoad(G3dTex *tex, int beginAndEnd) {
    if (beginAndEnd != 0) {
        GX_BeginLoadTex();
    }
    unsigned int size = tex->texSize * 8;

    if (size != 0) {
        GX_LoadTex((char *)tex + tex->texDataOffset, (tex->texKey & 0xffff) * 8, size);
        tex->texFlags |= 1;
    }
    unsigned int size4x4 = tex->tex4x4Size * 8;

    if (size4x4 != 0) {
        unsigned int key = tex->tex4x4Key & 0xffff;
        unsigned int address = key * 8;
        char *indexData = (char *)tex + tex->tex4x4IndexOffset;

        GX_LoadTex((char *)tex + tex->tex4x4DataOffset, address, size4x4);
        unsigned int low = ((key * 8) & 0x1ffff) >> 1;
        unsigned int high = (address & 0x40000) >> 2;

        GX_LoadTex(indexData, low + 0x20000 + high, size4x4 >> 1);
        tex->tex4x4Flags |= 1;
    }
    if (beginAndEnd != 0) {
        GX_EndLoadTex();
    }
}
