#include "../game/model_commands.h"
#include <nnsys/g3d_ge.h>

#include "../game/library_objects.h"

typedef long long s64;

void NNSi_G3dSendTexSRTSi3d(G3dMatResult *s) {
    int c[15];

    if (s->flags & 8) {
        c[0] = 0x00101710;
    } else {
        c[0] = 0x00101910;
    }
    c[1] = 3;
    c[13] = 0;
    c[14] = 2;
    c[10] = 0;
    c[9] = 0;
    c[8] = 0;
    c[7] = 0;
    c[5] = 0;
    c[4] = 0;
    c[3] = 0;
    if (s->flags & 4) {
        c[11] = 0;
        c[12] = 0;
        if (s->flags & 1) {
            c[2] = 0x1000;
            c[6] = 0x1000;
        } else {
            c[2] = s->scaleS;
            c[6] = s->scaleT;
        }
    } else if (s->flags & 1) {
        c[11] = -(s->transS << 4) * s->width;
        c[12] = -(s->transT << 4) * s->height;
        c[2] = 0x1000;
        c[6] = 0x1000;
    } else {
        c[11] = -(int)(((s64)s->scaleS * s->transS) >> 8) * s->width;
        c[12] = -(int)(((s64)s->scaleT * s->transT) >> 8) * s->height;
        c[2] = s->scaleS;
        c[6] = s->scaleT;
    }
    /* The bytes multiply the magnifications as signed numbers. */
    if (s->magW != 0x1000) {
        c[2] = (int)(((s64)(int)s->magW * c[2]) >> 12);
        c[11] = (int)(((s64)(int)s->magW * c[11]) >> 12);
    }
    if (s->magH != 0x1000) {
        c[6] = (int)(((s64)(int)s->magH * c[6]) >> 12);
        c[12] = (int)(((s64)(int)s->magH * c[12]) >> 12);
    }
    NNS_G3dGeBufferOP_N(c[0], (int *)&c + 1, 14);
}
