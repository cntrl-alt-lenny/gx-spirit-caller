/* gG3dSendTexMtxFuncs (16 bytes = 4 pointers). */

struct G3dMatResult;            /* game/library_objects.h */
struct G3dMatResult;
extern void G3d_SendTextureMatrix0(struct G3dMatResult *result);
extern void NNSi_G3dSendTexSRTSi3d(struct G3dMatResult *result);
extern void G3d_SendTextureMatrix2(struct G3dMatResult *result);
extern void G3d_SendTextureMatrix3(struct G3dMatResult *result);

void *gG3dSendTexMtxFuncs[4] = {
    (void *)G3d_SendTextureMatrix0,
    (void *)NNSi_G3dSendTexSRTSi3d,
    (void *)G3d_SendTextureMatrix2,
    (void *)G3d_SendTextureMatrix3,
};
