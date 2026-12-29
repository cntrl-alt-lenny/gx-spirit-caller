#include "../game/texture_matrices.h"
#include "../game/library_objects.h"

/* The texture matrix of a material without rotation whose scale is one: translation only. */
void texmtxCalc_flagRS_(int texMtx[4][4], const G3dMatResult *material) {
    texMtx[0][0] = 0x1000;
    texMtx[1][1] = 0x1000;
    texMtx[0][1] = 0;
    texMtx[3][0] = (0 - material->transS * material->width) * 16;
    texMtx[3][1] = material->transT * material->height * 16;
    texMtx[1][0] = 0;
}
