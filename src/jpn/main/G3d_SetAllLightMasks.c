#include "../game/model_resources.h"
#include <nitro/types.h>
#include "../game/library_objects.h"

void G3d_SetAllLightMasks(G3dModel *model, int lights) {
    u32 material;

    for (material = 0; material < model->materialCount; material++) {
        NNS_G3dMdlSetMdlLightEnableFlag(model, material, lights);
    }
}
