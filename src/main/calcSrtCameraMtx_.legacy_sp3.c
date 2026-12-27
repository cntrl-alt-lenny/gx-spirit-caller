#include <nitro/fx_mtx.h>
#include <nitro/types.h>

typedef struct {
    u8 _pad[0xec];
    fx32 x;
    fx32 y;
    fx32 z;
} Scale_021a18b8;

extern Scale_021a18b8 gG3dGlobal;
extern MtxFx33 data_021a1974;
extern MtxFx43 data_021a19e8;
extern int data_021a1904;
extern int data_021a1a18;

extern void MTX_Concat43(MtxFx33 *left, int *right, MtxFx43 *out);
extern void MTX_ScaleApply43(MtxFx43 *src, MtxFx43 *dst, fx32 x, fx32 y, fx32 z);
extern int MTX_Inverse43(MtxFx43 *src, int *out);

void calcSrtCameraMtx_(void) {
    MTX_Concat43(&data_021a1974, &data_021a1904, &data_021a19e8);
    MTX_ScaleApply43(&data_021a19e8, &data_021a19e8, gG3dGlobal.x, gG3dGlobal.y, gG3dGlobal.z);
    MTX_Inverse43(&data_021a19e8, &data_021a1a18);
}
