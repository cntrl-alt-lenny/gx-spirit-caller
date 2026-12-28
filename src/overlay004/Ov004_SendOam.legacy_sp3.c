#include "ov004_wifi.h"

extern void GX_LoadOAM(const void *src, unsigned int offset, u32 size);
extern void GXS_LoadOAM(const void *src, unsigned int offset, u32 size);

/* Task: sends the sprites of both displays to the screen. */
void Ov004_SendOam(UiTask *task, void *arg) {
    DC_FlushRange(gOv004_Oam, sizeof(gOv004_Oam->oam));
    GX_LoadOAM(gOv004_Oam->oam[UI_BOTTOM], 0, sizeof(gOv004_Oam->oam[0]));
    GXS_LoadOAM(gOv004_Oam->oam[UI_TOP], 0, sizeof(gOv004_Oam->oam[1]));
}
