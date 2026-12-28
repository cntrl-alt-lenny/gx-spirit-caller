/* gG3dTexMatrixFuncs (32 bytes = 8 pointers). */
#include "game/prototypes.h"

struct G3dMatResult;                /* game/library_objects.h */
extern void texmtxCalc_flag_(int texMtx[4][4], const struct G3dMatResult *material);
extern void texmtxCalc_flagS_(int texMtx[4][4], const struct G3dMatResult *material);
extern void texmtxCalc_flagR_(int texMtx[4][4], const struct G3dMatResult *material);
extern void texmtxCalc_flagRS_(int texMtx[4][4], const struct G3dMatResult *material);
extern void texmtxCalc_flagT_(int texMtx[4][4], const struct G3dMatResult *material);
extern void texmtxCalc_flagTS_(int texMtx[4][4], const struct G3dMatResult *material);
extern void texmtxCalc_flagTR_(int texMtx[4][4], const struct G3dMatResult *material);

void *gG3dTexMatrixFuncs[8] = {
    (void *)texmtxCalc_flag_,
    (void *)texmtxCalc_flagS_,
    (void *)texmtxCalc_flagR_,
    (void *)texmtxCalc_flagRS_,
    (void *)texmtxCalc_flagT_,
    (void *)texmtxCalc_flagTS_,
    (void *)texmtxCalc_flagTR_,
    (void *)G3d_MakeTextureIdentity0,
};
