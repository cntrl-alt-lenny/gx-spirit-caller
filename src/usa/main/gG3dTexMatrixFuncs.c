#include "../game/texture_matrices.h"
#include "../game/model_callbacks.h"

/* gG3dTexMatrixFuncs (32 bytes = 8 pointers). */
#include "../game/prototypes.h"

struct G3dMatResult;                /* game/library_objects.h */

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
