#include "../game/texture_matrices.h"
#include "../game/model_callbacks.h"

#include <nnsys/g3d_ge.h>

typedef long long s64;
struct TextureMatrixValues {
    int values[14];
};
struct TextureMatrixCommand {
    int cmd;
    int mode;
    struct TextureMatrixValues m;
    int zero;
    int scale;
    int type;
};
void G3d_SendTextureMatrix2(G3dMatResult *result) {
    struct TextureMatrixCommand c;
    int zero = 0;
    if (result->flags & G3D_RESULT_TEXMTX) {
        c.cmd = 0x101610;
    } else {
        c.cmd = 0x101810;
    }
    c.mode = 3;
    c.type = 2;
    c.m.values[2] = c.m.values[3] = c.m.values[6] = c.m.values[7] = c.m.values[8] = c.m.values[9] =
            c.m.values[10] = c.m.values[11] = c.zero = 0;
    c.scale = 0x1000;
    gG3dTextureMatrixFuncs2[result->flags & 7](c.m.values, result);
    if (result->magW != 0x1000) {
        c.m.values[0] = (int)(((s64)result->magW * c.m.values[0]) >> 12);
        c.m.values[1] = (int)(((s64)result->magW * c.m.values[1]) >> 12);
        c.m.values[12] = (int)(((s64)result->magW * c.m.values[12]) >> 12);
    }
    if (result->magH != 0x1000) {
        c.m.values[4] = (int)(((s64)result->magH * c.m.values[4]) >> 12);
        c.m.values[5] = (int)(((s64)result->magH * c.m.values[5]) >> 12);
        c.m.values[13] = (int)(((s64)result->magH * c.m.values[13]) >> 12);
    }
    NNS_G3dGeBufferOP_N(c.cmd, (int *)&c + 1, 0x12);
}
