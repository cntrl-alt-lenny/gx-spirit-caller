#pragma thumb on

#include <nitro/fx_mtx.h>

void MTX_RotX33_(MtxFx33 *p, int b, int a) {
    p->m[0] = 0x1000;
    p->m[1] = 0;
    p->m[2] = 0;
    p->m[3] = 0;
    p->m[4] = a;
    p->m[5] = b;
    p->m[6] = 0;
    p->m[7] = -b;
    p->m[8] = a;
}

#pragma thumb reset
