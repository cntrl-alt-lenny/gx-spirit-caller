#include "../game/texture_matrices.h"
#include "../game/library_objects.h"

typedef long long s64;

/* The texture matrix of a material without rotation: scale and translation. */
void texmtxCalc_flagR_(int texMtx[4][4], const G3dMatResult *material) {
    texMtx[0][0] = material->scaleS;
    texMtx[1][1] = material->scaleT;
    texMtx[0][1] = 0;
    texMtx[3][0] = material->width * (0 - (int)(((s64)material->scaleS * material->transS) >> 8));
    texMtx[3][1] = material->height * (material->scaleT * -2 + 0x2000) * 8 +
                   material->height * (int)(((s64)material->scaleT * material->transT) >> 8);
    texMtx[1][0] = 0;
}
