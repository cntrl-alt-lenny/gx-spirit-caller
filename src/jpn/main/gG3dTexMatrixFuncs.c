#include "../game/model_callbacks.h"

/* gG3dTexMatrixFuncs (32 bytes = 8 pointers). */
#include "../game/prototypes.h"

struct G3dMatResult;                /* game/library_objects.h */
extern void texmtxCalc_flag_(int texMtx[4][4], const struct G3dMatResult *material);
extern void texmtxCalc_flagS_(int texMtx[4][4], const struct G3dMatResult *material);
extern void texmtxCalc_flagR_(int texMtx[4][4], const struct G3dMatResult *material);
extern void texmtxCalc_flagRS_(int texMtx[4][4], const struct G3dMatResult *material);
extern void texmtxCalc_flagT_(int texMtx[4][4], const struct G3dMatResult *material);
extern void texmtxCalc_flagTS_(int texMtx[4][4], const struct G3dMatResult *material);
extern void texmtxCalc_flagTR_(int texMtx[4][4], const struct G3dMatResult *material);

TextureTransform gG3dTexMatrixFuncs[8] = {
    (TextureTransform)texmtxCalc_flag_,
    (TextureTransform)texmtxCalc_flagS_,
    (TextureTransform)texmtxCalc_flagR_,
    (TextureTransform)texmtxCalc_flagRS_,
    (TextureTransform)texmtxCalc_flagT_,
    (TextureTransform)texmtxCalc_flagTS_,
    (TextureTransform)texmtxCalc_flagTR_,
    (TextureTransform)G3d_MakeTextureIdentity0,
};
