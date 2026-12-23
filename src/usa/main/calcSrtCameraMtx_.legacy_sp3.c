#include <nitro/fx_mtx.h>
#include <nitro/types.h>

typedef struct {
    u8 _pad[0xec];
    fx32 x;
    fx32 y;
    fx32 z;
} Scale_021a18b8;

extern Scale_021a18b8 data_021a17d8;
extern MtxFx33 data_021a1894;
extern MtxFx43 data_021a1908;
extern int data_021a1824;
extern int data_021a1938;

extern void MTX_Concat43(MtxFx33 *a, int *b, MtxFx43 *c);
extern void MTX_ScaleApply43(MtxFx43 *src, MtxFx43 *dst, fx32 x, fx32 y, fx32 z);
extern void MTX_Inverse43(MtxFx43 *a, int *b);

void calcSrtCameraMtx_(void)
{
    MTX_Concat43(&data_021a1894, &data_021a1824, &data_021a1908);
    MTX_ScaleApply43(&data_021a1908, &data_021a1908, data_021a17d8.x, data_021a17d8.y, data_021a17d8.z);
    MTX_Inverse43(&data_021a1908, &data_021a1938);
}
