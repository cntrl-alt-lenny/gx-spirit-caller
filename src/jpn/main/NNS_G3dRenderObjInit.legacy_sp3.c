#include <nitro/mi.h>

extern int gG3dDefaultBlendMatFunc;
extern int gG3dAnmBlendJntFunc;
extern int gG3dDefaultBlendVisFunc;

typedef struct {
    char _pad0[0x4];
    int  f_4;
    char _pad8[0x4];
    int  f_c;
    char _pad10[0x4];
    int  f_14;
    char _pad18[0x4];
    int  f_1c;
    char _pad20[0x34];   /* total 0x54 */
} state_0208205c_t;

void NNS_G3dRenderObjInit(state_0208205c_t *p, int arg) {
    Fill32(0, p, 0x54);
    p->f_c = gG3dDefaultBlendMatFunc;
    p->f_14 = gG3dAnmBlendJntFunc;
    p->f_1c = gG3dDefaultBlendVisFunc;
    p->f_4 = arg;
}
