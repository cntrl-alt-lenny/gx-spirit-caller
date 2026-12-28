#include <nitro/fx_mtx.h>
#include <nitro/types.h>

typedef struct {
    u8 _pad[0xec];
    fx32 x;
    fx32 y;
    fx32 z;
} Scale_021a18b8;

extern Scale_021a18b8 gG3dGlobal;
extern MtxFx33 gG3dGlobal_ModelRotation;
extern MtxFx43 gG3dGlobal_SrtCameraMtx;
extern int gNNS_G3dGlb_CameraMtx;
extern MtxFx43 gNNS_G3dGlb_InvSrtCameraMtx;

struct Matrix43;
extern void MTX_Concat43(struct Matrix43 *left, struct Matrix43 *right, struct Matrix43 *out);
extern void MTX_ScaleApply43(MtxFx43 *src, MtxFx43 *dst, fx32 x, fx32 y, fx32 z);
extern int MTX_Inverse43(const MtxFx43 *src, MtxFx43 *dst);

void calcSrtCameraMtx_(void) {
    /* the rotation is followed by the translation: together a 4x3 matrix */
    MTX_Concat43((struct Matrix43 *)&gG3dGlobal_ModelRotation,
                 (struct Matrix43 *)&gNNS_G3dGlb_CameraMtx,
                 (struct Matrix43 *)&gG3dGlobal_SrtCameraMtx);
    MTX_ScaleApply43(&gG3dGlobal_SrtCameraMtx, &gG3dGlobal_SrtCameraMtx, gG3dGlobal.x, gG3dGlobal.y, gG3dGlobal.z);
    MTX_Inverse43(&gG3dGlobal_SrtCameraMtx, &gNNS_G3dGlb_InvSrtCameraMtx);
}
