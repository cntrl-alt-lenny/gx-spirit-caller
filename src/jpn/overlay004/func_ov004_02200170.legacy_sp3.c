#include "ov004_wifi.h"

extern void GX_LoadOAM(void *dst, int src, unsigned int n);
extern void GXS_LoadOAM(void *dst, int off, unsigned int len);

void func_ov004_02200170(UiTask *task, void *arg) {
    DC_FlushRange(data_ov004_02293a50, 0x800);
    GX_LoadOAM(data_ov004_02293a50->oam[0], 0, 0x400);
    GXS_LoadOAM(data_ov004_02293a50->oam[1], 0, 0x400);
}
