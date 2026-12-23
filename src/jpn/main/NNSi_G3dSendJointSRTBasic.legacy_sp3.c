#include <nnsys/g3d_ge.h>

typedef struct {
    unsigned int flags;
} Obj_020856a0_t;

void NNSi_G3dSendJointSRTBasic(Obj_020856a0_t *a0) {
    unsigned int flags = a0->flags;

    if (!(flags & 4)) {
        if (!(flags & 2)) {
            NNS_G3dGeBufferOP_N(0x19, (char *)a0 + 0x28, 0xc);
        } else {
            NNS_G3dGeBufferOP_N(0x1c, (char *)a0 + 0x4c, 3);
        }
    } else if (!(flags & 2)) {
        NNS_G3dGeBufferOP_N(0x1a, (char *)a0 + 0x28, 9);
    }

    if (!(a0->flags & 1)) {
        NNS_G3dGeBufferOP_N(0x1b, (char *)a0 + 0x4, 3);
    }
}
