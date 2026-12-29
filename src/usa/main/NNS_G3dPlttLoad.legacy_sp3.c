#include "../game/model_resources.h"
#include <nitro/gx_load.h>

#include "../game/library_objects.h"

void NNS_G3dPlttLoad(G3dTex *tex, int beginAndEnd) {
    if (beginAndEnd != 0) {
        GX_BeginLoadTexPltt();
    }
    GX_LoadTexPltt((char *)tex + tex->plttDataOffset, (tex->plttKey & 0xffff) * 8,
                   tex->plttSize * 8);
    tex->plttFlags |= 1;
    if (beginAndEnd != 0) {
        GX_EndLoadTexPltt();
    }
}
