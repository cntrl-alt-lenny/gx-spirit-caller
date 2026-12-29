#ifndef GAME_MATRIX_OPS_H_
#define GAME_MATRIX_OPS_H_

#include <nitro/fx_mtx.h>
#include <nitro/vec.h>

/* Build and invert matrices and transform vectors. */

extern int MTX_Inverse43(const MtxFx43 *src, MtxFx43 *dst);
extern void MTX_Rot22_(int *matrix, int sinAngle, int cosAngle);
extern void MTX_ScaleApply22(int *in, int *out, int m01, int m23);
extern void MTX_ScaleApply33(const fx32 src[9], fx32 dst[9], fx32 x, fx32 y, fx32 z);
extern void MTX_SetScale22_(int *matrix, int scaleX, int scaleY);
extern MtxFx43 *NNS_G3dGlbGetInvV(void);
extern void VEC_CrossProduct(Vec3 *left, Vec3 *right, Vec3 *result);

#endif /* GAME_MATRIX_OPS_H_ */
