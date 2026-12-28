#include <nitro/types.h>
#include "../game/library_objects.h"

extern void NNS_G3dMdlSetMdlLightEnableFlag(G3dModel *model, int material, int lights);

void G3d_SetAllLightMasks(G3dModel *model, int lights) {
    u32 material;

    for (material = 0; material < model->materialCount; material++) {
        NNS_G3dMdlSetMdlLightEnableFlag(model, material, lights);
    }
}
