#include <nitro/types.h>
#include "../game/library_objects.h"

extern void NNS_G3dMdlSetMdlCullMode(G3dModel *model, int material, int cull);

void G3d_SetAllCullModes(G3dModel *model, int cull) {
    u32 material;

    for (material = 0; material < model->materialCount; material++) {
        NNS_G3dMdlSetMdlCullMode(model, material, cull);
    }
}
