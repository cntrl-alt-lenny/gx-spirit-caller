#include "game/card_file_data.h"
#include "game/card_text.h"
#include "game/link_kind.h"
#include <nitro/gx_load.h>
#include <nitro/mi.h>

#define SCREEN_MAP_SIZE (24 * MAP_COLUMNS * 2)  /* the rows of a map that the screen shows */

extern void Layer_SetScroll(u32 layer, u32 x, u32 y);

/* Hides both layers of the card text; when it is shown, clears them, loads the palettes, the
 * page icons and, with a link, the signal icons, and forgets the card. */
void CardText_SetVisible(int active) {
    gCardText.visible = active;
    if (Layer_IsSubBackground(gCardText.background)) {
        u32 enabled = REG_DB_DISPCNT & PLANES_MASK;
        int background = Layer_GetBackgroundPlaneBit(gCardText.background);
        int foreground = Layer_GetBackgroundPlaneBit(gCardText.foreground);

        enabled = (enabled >> 8) & ~(background | foreground);
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(enabled);
    } else {
        u32 enabled = REG_DISPCNT & PLANES_MASK;
        int background = Layer_GetBackgroundPlaneBit(gCardText.background);
        int foreground = Layer_GetBackgroundPlaneBit(gCardText.foreground);

        enabled = (enabled >> 8) & ~(background | foreground);
        REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(enabled);
    }
    if (!gCardText.visible) {
        return;
    }
    gCardText.attribute = -1;
    gCardText.icon = -1;
    Layer_SetScroll(gCardText.background, 0, 0);
    MIi_CpuClearFast(0, Layer_GetTiles(gCardText.background), TILE_SIZE);
    MIi_CpuClearFast(0, Layer_GetMap(gCardText.background), SCREEN_MAP_SIZE);
    Layer_SetScroll(gCardText.foreground, -4, 0);
    MIi_CpuClearFast(0, Layer_GetMap(gCardText.foreground), SCREEN_MAP_SIZE);
    if (Layer_IsSubBackground(gCardText.background)) {
        GXS_LoadBGPltt(gTextPalette, 0, PALETTE_SIZE);
        GXS_LoadBGPltt(gTextPalette, PALETTE_SIZE, PALETTE_SIZE);
    } else {
        GX_LoadBGPltt(gTextPalette, 0, PALETTE_SIZE);
        GX_LoadBGPltt(gTextPalette, PALETTE_SIZE, PALETTE_SIZE);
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
        void *file = File_Load(
            Link_GetKind() == LINK_WIFI ? gCardTextWifiIconsPath : gCardTextWirelessIconsPath, 4, 0);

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
