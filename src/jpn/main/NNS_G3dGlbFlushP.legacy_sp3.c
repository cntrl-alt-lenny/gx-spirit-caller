#include <nnsys/g3d_ge.h>

typedef struct {
    int type;
    unsigned char data[0xfc - 4];
    unsigned int flags;
} Data_021a18b8;

extern Data_021a18b8 gG3dGlobal;

void NNS_G3dGlbFlushP(void) {
    int *p = (int *)&gG3dGlobal;
    int type = *p++;

    NNS_G3dGeBufferOP_N(type, p, 0x3e);
    gG3dGlobal.flags &= ~1;
    gG3dGlobal.flags &= ~2;
}
