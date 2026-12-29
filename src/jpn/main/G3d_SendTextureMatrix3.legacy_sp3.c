#include "../game/texture_matrices.h"
#include "../game/model_callbacks.h"

#include <nnsys/g3d_ge.h>
#include "../game/object3d.h"

typedef long long s64;

/* Switch to the texture matrix, load or multiply it, then restore position/vector mode. */
void G3d_SendTextureMatrix3(G3dMatResult *result) {
    int commands[19];

    if (result->flags & G3D_RESULT_TEXMTX) {
        commands[0] = 0x101610;
    } else {
        commands[0] = 0x101810;
    }
    commands[1] = MTX_MODE_TEXTURE;
    commands[18] = MTX_MODE_POSITION_VECTOR;
    commands[17] = SCALE_ONE;
    commands[4] = commands[5] = commands[8] = commands[9] = commands[10] = commands[11] =
        commands[12] = commands[13] = commands[16] = 0;
    if (result->flags & G3D_RESULT_SCALE_ONE) {
        result->scaleS = result->scaleT = SCALE_ONE;
    }
    if (result->flags & G3D_RESULT_ROT_ZERO) {
        result->rotCos = SCALE_ONE;
        result->rotSin = 0;
    }
    if (result->flags & G3D_RESULT_TRANS_ZERO) {
        result->transS = result->transT = 0;
    }
    gG3dTextureMatrix3Funcs[result->flags & 7](&commands[2], result);
    if (result->magW != SCALE_ONE) {
        commands[2] = (int)(((s64)result->magW * commands[2]) >> 12);
        commands[3] = (int)(((s64)result->magW * commands[3]) >> 12);
        commands[14] = (int)(((s64)result->magW * commands[14]) >> 12);
    }
    if (result->magH != SCALE_ONE) {
        commands[6] = (int)(((s64)result->magH * commands[6]) >> 12);
        commands[7] = (int)(((s64)result->magH * commands[7]) >> 12);
        commands[15] = (int)(((s64)result->magH * commands[15]) >> 12);
    }
    NNS_G3dGeBufferOP_N(commands[0], (void *)((unsigned int)commands + sizeof(int)), 18);
}
