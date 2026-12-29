#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

#include "game/picture_data.h"

extern void G2d_SetImageAddress(int *base, int idx, int value);

void NNS_G2dLoadImage1DMapping(PictureData *h, int offset, int mode, int *out) {
    unsigned int flags = h->mappingFlags;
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
    DC_FlushRange(h->data, h->dataSize);
    switch (mode) {
    case 0:
        GX_BeginLoadTex();
        GX_LoadTex(h->data, offset, h->dataSize);
        GX_EndLoadTex();
        break;
    case 1:
        GX_LoadOBJ(h->data, offset, h->dataSize);
        break;
    case 2:
        GXS_LoadOBJ(h->data, offset, h->dataSize);
        break;
    }
    if (h->mappingFlags == 0) {
        switch (h->unk02) {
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
        switch (h->unk00) {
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
        out[3] = h->unk02;
        out[4] = h->unk00;
    }
    out[5] = h->unk04;
    out[6] = 0;
    out[7] = 1;
    out[8] = h->mappingFlags;
    G2d_SetImageAddress(out, mode, offset);
}
