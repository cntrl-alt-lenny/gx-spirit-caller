#include "../game/matrix_ops.h"
#include "../game/model_matrices.h"
#include <nitro/fx_mtx.h>

#include "../game/library_objects.h"

extern G3dGlobal gG3dGlobal;
extern MtxFx43 gG3dGlb_InvViewMtx;

MtxFx43 *NNS_G3dGlbGetInvV(void) {
    if ((gG3dGlobal.flags & 8) == 0) {
        MTX_Inverse43(&gNNS_G3dGlb_CameraMtx, &gG3dGlb_InvViewMtx);
        gG3dGlobal.flags |= 8;
    }
    return &gG3dGlb_InvViewMtx;
}
