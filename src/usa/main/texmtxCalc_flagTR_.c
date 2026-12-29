#include "../game/texture_matrices.h"
#include "../game/library_objects.h"

/* The texture matrix of a material without translation and rotation: scale only. */
void texmtxCalc_flagTR_(int texMtx[4][4], const G3dMatResult *material) {
    texMtx[0][0] = material->scaleS;
    texMtx[1][1] = material->scaleT;
    texMtx[0][1] = 0;
    texMtx[3][0] = 0;
    texMtx[3][1] = material->height * (material->scaleT * -2 + 0x2000) * 8;
    texMtx[1][0] = 0;
}
