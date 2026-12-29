#include "../game/model_globals.h"
#include "../game/matrix_ops.h"
#include "../game/model_commands.h"
#include "../game/model_matrices.h"

#include <nitro/fx_mtx.h>
#include <nitro/types.h>

struct Matrix43;
extern void MTX_Concat43(struct Matrix43 *left, struct Matrix43 *right, struct Matrix43 *out);
extern void MTX_ScaleApply43(MtxFx43 *src, MtxFx43 *dst, fx32 x, fx32 y, fx32 z);

void calcSrtCameraMtx_(void) {
    /* the rotation is followed by the translation: together a 4x3 matrix */
    MTX_Concat43((struct Matrix43 *)&gG3dGlobal_ModelRotation,
                 (struct Matrix43 *)&gNNS_G3dGlb_CameraMtx,
                 (struct Matrix43 *)&gG3dGlobal_SrtCameraMtx);
    MTX_ScaleApply43(&gG3dGlobal_SrtCameraMtx, &gG3dGlobal_SrtCameraMtx, gG3dGlobal.scaleX, gG3dGlobal.scaleY, gG3dGlobal.scaleZ);
    MTX_Inverse43(&gG3dGlobal_SrtCameraMtx, &gNNS_G3dGlb_InvSrtCameraMtx);
}
