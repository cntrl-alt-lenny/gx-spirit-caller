#include "../game/ov006_core.h"

extern char gOv006_PathPulldown[];              /* /trunk/pulldown */
extern char gOv006_PathPulldownJump[];          /* /trunk/pulldown_jump */

/* The tiles and colours of the window, and its map, which Ov006_DrawPopupWindow takes apart. */
int Ov006_LoadPopupWindow(Popup *popup) {
    PopupMenu *menu;
    void *file;
    GraphicsLoadRequest load;

    menu = &(gSave.language == LANGUAGE_JAPANESE ? gOv006_PopupsJapanese
        : gOv006_Popups)[popup->menu];
    if (popup->windowMap != 0) {
        Memory_FreeBlock(popup->windowMap);
        popup->windowMap = 0;
    }
    popup->windowMap = Memory_AllocForGroup(WINDOW_MAP_SIZE, 4, 0);
    if (menu->isJump == 0) {
        file = File_Load(gOv006_PathPulldown, 4, 0);
    } else {
        file = File_Load(gOv006_PathPulldownJump, 4, 0);
    }
    GraphicsLoad_Init(&load);
    load.file = file;
    load.layer = LAYER_DB_BG1;
    load.map = -1;
    load.tileOffset = popup->windowTile * TILE_SIZE;
    load.paletteOffset = popup->windowPalette * PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    MIi_CpuCopy16(GraphicsFile_GetMap(file), popup->windowMap, WINDOW_MAP_SIZE);
    Memory_Free(file);
    return 1;
}
