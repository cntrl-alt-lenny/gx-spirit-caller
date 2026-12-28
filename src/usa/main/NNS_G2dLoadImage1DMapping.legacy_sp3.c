#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

typedef struct {
    unsigned short f0, f2;
    int f4;
    unsigned int f8;
    int fc;
    int f10;
    void *f14;
} Hdr;

extern void G2d_SetImageAddress(int *base, int idx, int value);

void NNS_G2dLoadImage1DMapping(Hdr *h, int offset, int mode, int *out) {
    unsigned int flags = h->f8;
    int v;

    switch (mode) {
    case 0:
        break;
    case 1:
        *(unsigned int *)0x04000000 = (*(unsigned int *)0x04000000 & 0xffcfffef) | flags;
        break;
    case 2:
        *(unsigned int *)0x04001000 = (*(unsigned int *)0x04001000 & 0xffcfffef) | flags;
        break;
    }
    DC_FlushRange(h->f14, h->f10);
    switch (mode) {
    case 0:
        GX_BeginLoadTex();
        GX_LoadTex(h->f14, offset, h->f10);
        GX_EndLoadTex();
        break;
    case 1:
        GX_LoadOBJ(h->f14, offset, h->f10);
        break;
    case 2:
        GXS_LoadOBJ(h->f14, offset, h->f10);
        break;
    }
    if (h->f8 == 0) {
        switch (h->f2) {
        case 1:
            v = 0;
            break;
        case 2:
            v = 1;
            break;
        case 4:
            v = 2;
            break;
        case 8:
            v = 3;
            break;
        case 16:
            v = 4;
            break;
        case 32:
            v = 5;
            break;
        default:
            v = 0;
            break;
        }
        out[3] = v;
        switch (h->f0) {
        case 1:
            v = 0;
            break;
        case 2:
            v = 1;
            break;
        case 4:
            v = 2;
            break;
        case 8:
            v = 3;
            break;
        case 16:
            v = 4;
            break;
        case 32:
            v = 5;
            break;
        default:
            v = 0;
            break;
        }
        out[4] = v;
    } else {
        out[3] = h->f2;
        out[4] = h->f0;
    }
    out[5] = h->f4;
    out[6] = 0;
    out[7] = 1;
    out[8] = h->f8;
    G2d_SetImageAddress(out, mode, offset);
}
