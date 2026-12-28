#include <nitro/types.h>
#include "../game/library_objects.h"

extern void NNS_G3dMdlSetMdlLightEnableFlag(G3dModel *p, int i, int arg2);

void G3d_SetAllLightMasks(G3dModel *model, int arg1) {
    u32 i;
    for (i = 0; i < model->materialCount; i++) {
        NNS_G3dMdlSetMdlLightEnableFlag(model, i, arg1);
    }
}
