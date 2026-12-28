#include <nnsys/g3d_ge.h>
#include "../game/library_objects.h"

extern void (*gG3dTexMatrixFuncs[])(int *matrix, G3dMatResult *result);
void G3d_SendTextureMatrix0(G3dMatResult *result) {
    int b[19];
    if (result->flags & G3D_RESULT_TEXMTX) b[0] = 0x101610;
    else b[0] = 0x101810;
    b[1] = 3;
    b[18] = 2;
    b[4] = b[5] = b[8] = b[9] = b[10] = b[11] = b[12] = b[13] = b[16] = 0;
    b[17] = 0x1000;
    gG3dTexMatrixFuncs[result->flags & 7](&b[2], result);
    if (result->magW != 0x1000) {
        b[2] = (long long)result->magW * b[2] >> 12;
        b[3] = (long long)result->magW * b[3] >> 12;
        b[14] = (long long)result->magW * b[14] >> 12;
    }
    if (result->magH != 0x1000) {
        b[6] = (long long)result->magH * b[6] >> 12;
        b[7] = (long long)result->magH * b[7] >> 12;
        b[15] = (long long)result->magH * b[15] >> 12;
    }
    NNS_G3dGeBufferOP_N(b[0], (int *)&b + 1, 0x12);
}
