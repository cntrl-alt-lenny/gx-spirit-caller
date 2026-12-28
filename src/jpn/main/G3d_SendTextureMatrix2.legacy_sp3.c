#include <nnsys/g3d_ge.h>
#include "../game/library_objects.h"

typedef long long s64;
struct Matrix { int v[14]; };
struct Command { int cmd; int mode; struct Matrix m; int zero; int scale; int type; };
extern void (*gG3dTextureMatrixFuncs2[8])(int *matrix, G3dMatResult *result);
void G3d_SendTextureMatrix2(G3dMatResult *result)
{
    struct Command c;
    int zero = 0;
    if (result->flags & G3D_RESULT_TEXMTX) c.cmd = 0x101610;
    else c.cmd = 0x101810;
    c.mode = 3;
    c.type = 2;
    c.m.v[2] = c.m.v[3] = c.m.v[6] = c.m.v[7] = c.m.v[8] = c.m.v[9] = c.m.v[10] = c.m.v[11] = c.zero = 0;
    c.scale = 0x1000;
    gG3dTextureMatrixFuncs2[result->flags & 7](c.m.v, result);
    if (result->magW != 0x1000) {
        c.m.v[0] = (int)(((s64)result->magW * c.m.v[0]) >> 12);
        c.m.v[1] = (int)(((s64)result->magW * c.m.v[1]) >> 12);
        c.m.v[12] = (int)(((s64)result->magW * c.m.v[12]) >> 12);
    }
    if (result->magH != 0x1000) {
        c.m.v[4] = (int)(((s64)result->magH * c.m.v[4]) >> 12);
        c.m.v[5] = (int)(((s64)result->magH * c.m.v[5]) >> 12);
        c.m.v[13] = (int)(((s64)result->magH * c.m.v[13]) >> 12);
    }
    NNS_G3dGeBufferOP_N(c.cmd, (int *)&c + 1, 0x12);
}
