typedef unsigned int u32;

extern int NNS_G3dGeBufferOP_N(int id, char *p, int n);

int NNSi_G3dSendJointSRTMaya(u32 *p)
{
    int need;
    char *b = (char *)p;
    u32 f;
    int t;
    f = *p;
    need = 0;
    if (!(f & 4)) {
        need = 1;
    }
    if ((f & 0x20) && !(f & 8)) {
        if (need != 0) {
            NNS_G3dGeBufferOP_N(0x1c, b + 0x4c, 3);
            need = 0;
        }
        NNS_G3dGeBufferOP_N(0x1b, b + 0x10, 3);
    }
    if (!(*p & 2)) {
        if (need != 0) {
            NNS_G3dGeBufferOP_N(0x19, b + 0x28, 0xc);
        } else {
            NNS_G3dGeBufferOP_N(0x1a, b + 0x28, 9);
        }
    } else if (need != 0) {
        NNS_G3dGeBufferOP_N(0x1c, b + 0x4c, 3);
    }
    t = *p & 1;
    if (t != 0) {
        return t;
    }
    return NNS_G3dGeBufferOP_N(0x1b, b + 4, 3);
}
