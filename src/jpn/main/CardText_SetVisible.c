#include "../game/card_text.h"
#include <nitro/gx_load.h>
#include <nitro/mi.h>

extern char gCardTextPageIconsPath[], gCardTextWifiIconsPath[], gCardTextWirelessIconsPath[];
extern void Layer_SetScroll(u32 layer, u32 x, u32 y);

void CardText_SetVisible(int active) {
    gCardText.visible = active;
    if (Layer_IsOnSubEngine(gCardText.background)) {
        u32 enabled = REG_DB_DISPCNT & 0x1f00;
        int background = Layer_GetPlaneBit(gCardText.background);
        int foreground = Layer_GetPlaneBit(gCardText.foreground);

        enabled = (enabled >> 8) & ~(background | foreground);
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (enabled << 8);
    } else {
        u32 enabled = REG_DISPCNT & 0x1f00;
        int background = Layer_GetPlaneBit(gCardText.background);
        int foreground = Layer_GetPlaneBit(gCardText.foreground);

        enabled = (enabled >> 8) & ~(background | foreground);
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | (enabled << 8);
    }
    if (!gCardText.visible) {
        return;
    }
    gCardText.attribute = -1;
    gCardText.icon = -1;
    Layer_SetScroll(gCardText.background, 0, 0);
    MIi_CpuClearFast(0, Layer_GetTiles(gCardText.background), 0x20);
    MIi_CpuClearFast(0, Layer_GetMap(gCardText.background), 0x600);
    Layer_SetScroll(gCardText.foreground, -4, 0);
    MIi_CpuClearFast(0, Layer_GetMap(gCardText.foreground), 0x600);
    if (Layer_IsOnSubEngine(gCardText.background)) {
        GXS_LoadBGPltt(gTextPalette, 0, 0x20);
        GXS_LoadBGPltt(gTextPalette, 0x20, 0x20);
    } else {
        GX_LoadBGPltt(gTextPalette, 0, 0x20);
        GX_LoadBGPltt(gTextPalette, 0x20, 0x20);
    }
    {
        GraphicsLoadRequest load;
        void *file = File_Load(gCardTextPageIconsPath, 4, 0);

        GraphicsLoad_Init(&load);
        load.file = file;
        load.layer = (unsigned short)gCardText.background;
        load.map = -1;
        load.tileOffset = 0x5200;
        load.paletteOffset = 0x80;
        GraphicsLoad_Run(&load);
        Memory_Free(file);
    }
    if (Link_GetKind()) {
        GraphicsLoadRequest load;
        void *file = File_Load(Link_GetKind() == 2 ? gCardTextWifiIconsPath : gCardTextWirelessIconsPath, 4, 0);

        GraphicsLoad_Init(&load);
        load.file = file;
        load.layer = (unsigned short)gCardText.background;
        load.map = -1;
        load.tileOffset = 0x20;
        load.paletteOffset = 0xa0;
        GraphicsLoad_Run(&load);
        Memory_Free(file);
    }
    gCardText.id = -1;
    gCardText.hasCard = gCardText.id > 0;
}
