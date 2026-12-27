#include <nnsys/g3d_ge.h>

typedef long long s64;
struct Obj {
    int flags;
    int pos[3];
    int scale[3];
    int origin[3];
    int matrix[9];
    int factor[3];
};

void NNSi_G3dSendJointSRTSi3d(struct Obj *p) {
    int v[3];
    int special = 0;
    int mask = p->flags & 0x18;

    if (mask == 0) {
        NNS_G3dGeBufferOP_N(0x1b, p->origin, 3);
    }
    if (!(p->flags & 4)) {
        if (mask != 0) {
            special = 1;
        } else {
            v[0] = (int)(((s64)p->factor[0] * p->scale[0]) >> 12);
            v[1] = (int)(((s64)p->factor[1] * p->scale[1]) >> 12);
            v[2] = (int)(((s64)p->factor[2] * p->scale[2]) >> 12);
            NNS_G3dGeBufferOP_N(0x1c, v, 3);
        }
    }
    if (!(p->flags & 2)) {
        if (special) {
            NNS_G3dGeBufferOP_N(0x19, p->matrix, 0xc);
        } else {
            NNS_G3dGeBufferOP_N(0x1a, p->matrix, 9);
        }
    } else {
        if (special) {
            NNS_G3dGeBufferOP_N(0x1c, p->factor, 3);
        }
    }
    if (mask == 0) {
        NNS_G3dGeBufferOP_N(0x1b, p->scale, 3);
    }
    if (!(p->flags & 1)) {
        NNS_G3dGeBufferOP_N(0x1b, p->pos, 3);
    }
}
