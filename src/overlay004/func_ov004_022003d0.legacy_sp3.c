#include "ov004_wifi.h"

extern void GX_LoadOAM(void *dst, int src, unsigned int n);
extern void GXS_LoadOAM(void *dst, int off, unsigned int len);

void func_ov004_022003d0(UiTask *task, void *arg) {
    DC_FlushRange(data_ov004_02293cb0, 0x800);
    GX_LoadOAM(data_ov004_02293cb0->oam[0], 0, 0x400);
    GXS_LoadOAM(data_ov004_02293cb0->oam[1], 0, 0x400);
}
