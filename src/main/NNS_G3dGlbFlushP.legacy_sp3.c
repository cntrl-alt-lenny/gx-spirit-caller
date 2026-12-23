#include <nnsys/g3d_ge.h>

typedef struct {
    int type;
    unsigned char data[0xfc - 4];
    unsigned int flags;
} Data_021a18b8;

extern Data_021a18b8 data_021a18b8;

void NNS_G3dGlbFlushP(void) {
    int *p = (int *)&data_021a18b8;
    int type = *p++;

    NNS_G3dGeBufferOP_N(type, p, 0x3e);
    data_021a18b8.flags &= ~1;
    data_021a18b8.flags &= ~2;
}
