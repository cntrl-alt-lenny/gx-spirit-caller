#include <nnsys/g3d_ge.h>
#include "../game/library_objects.h"

typedef long long s64;
extern void (*gG3dTextureMatrix3Funcs[])(int *matrix, G3dMatResult *result);
void G3d_SendTextureMatrix3(G3dMatResult *result) {
    int a[19];
    if (result->flags & G3D_RESULT_TEXMTX) a[0]=0x101610; else a[0]=0x101810;
    a[1]=3;
    a[18]=2;
    a[17]=0x1000;
    a[4]=a[5]=a[8]=a[9]=a[10]=a[11]=a[12]=a[13]=a[16]=0;
    if (result->flags & G3D_RESULT_SCALE_ONE) result->scaleS=result->scaleT=0x1000;
    if (result->flags & G3D_RESULT_ROT_ZERO) { result->rotCos=0x1000; result->rotSin=0; }
    if (result->flags & G3D_RESULT_TRANS_ZERO) result->transS=result->transT=0;
    gG3dTextureMatrix3Funcs[result->flags & 7](&a[2],result);
    if (result->magW != 0x1000) {
        a[2]=(int)(((s64)result->magW*a[2])>>12);
        a[3]=(int)(((s64)result->magW*a[3])>>12);
        a[14]=(int)(((s64)result->magW*a[14])>>12);
    }
    if (result->magH != 0x1000) {
        a[6]=(int)(((s64)result->magH*a[6])>>12);
        a[7]=(int)(((s64)result->magH*a[7])>>12);
        a[15]=(int)(((s64)result->magH*a[15])>>12);
    }
    NNS_G3dGeBufferOP_N(a[0],(void *)((unsigned int)a+4),0x12);
}
