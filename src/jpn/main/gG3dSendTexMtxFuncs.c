#include "../game/model_callbacks.h"

/* gG3dSendTexMtxFuncs (16 bytes = 4 pointers). */

struct G3dMatResult;            /* game/library_objects.h */
struct G3dMatResult;
extern void G3d_SendTextureMatrix0(struct G3dMatResult *result);
extern void NNSi_G3dSendTexSRTSi3d(struct G3dMatResult *result);
extern void G3d_SendTextureMatrix2(struct G3dMatResult *result);
extern void G3d_SendTextureMatrix3(struct G3dMatResult *result);

SendTexMtx gG3dSendTexMtxFuncs[4] = {
    G3d_SendTextureMatrix0,
    NNSi_G3dSendTexSRTSi3d,
    G3d_SendTextureMatrix2,
    G3d_SendTextureMatrix3,
};
