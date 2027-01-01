#include "game/ov019_core.h"

/* Collects the duelists and builds the screens: backgrounds, sprites and the first rows. */
int Ov019_InitList(DuelistList *list) {
    GraphicsLoadRequest load;
    SpriteFiles files;
    u16 colours[16];
    int i, y;

    MIi_CpuClearFast(0, &gOv019_List, sizeof(gOv019_List));
    GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, -16);
    GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, -16);
    Ov019_CollectDuelists(list);

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv019_PathSensekiUe, 4, 0);
    load.layer = LAYER_BG3;
    load.tileOffset = 0x40;
    load.useExtendedPalette = 1;
    load.paletteOffset = 0;
    load.extendedSlot = 3;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    if (list->count > 0) {
        /* The bars behind the name, the deck and the strength. */
        GraphicsLoad_Init(&load);
        load.file = File_Load(gOv019_PathNameBar, 4, 0);
        load.layer = LAYER_BG2;
        load.tileOffset = 0x4d00;
        load.useExtendedPalette = 1;
        load.paletteOffset = EXTENDED_PALETTE_SIZE;
        load.extendedSlot = 2;
        load.x = 13;
        load.y = 3;
        GraphicsLoad_Run(&load);
        load.extendedSlot = 7;
        load.keepTiles = 1;
        load.y = 8;
        GraphicsLoad_Run(&load);

        GraphicsLoad_Init(&load);
        load.file = File_Load(gOv019_PathTuyosaBar, 4, 0);
        load.layer = LAYER_BG2;
        load.tileOffset = 0x6640;
        load.useExtendedPalette = 1;
        load.paletteOffset = EXTENDED_PALETTE_SIZE;
        load.extendedSlot = 7;
        load.x = 13;
        load.y = 13;
        GraphicsLoad_Run(&load);
        Memory_Free(load.file);
    }

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv019_PathSensekiSita, 4, 0);
    load.layer = LAYER_DB_BG3;
    load.tileOffset = 0x40;
    load.useExtendedPalette = 1;
    load.paletteOffset = 0;
    load.extendedSlot = 3;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    if (list->count > 0) {
        /* A plate for each row. */
        GraphicsLoad_Init(&load);
        load.file = File_Load(gOv019_PathSensekiIta, 4, 0);
        load.layer = LAYER_DB_BG2;
        load.tileOffset = 0x3780;
        load.useExtendedPalette = 1;
        load.paletteOffset = EXTENDED_PALETTE_SIZE;
        load.extendedSlot = 2;
        load.left = 0;
        load.right = 28;
        load.top = 0;
        load.bottom = 3;
        load.useArea = 1;
        for (i = 0, y = 1; i < SHOWN_ROWS(list); y += 3, i++) {
            if (i > 0) {
                load.extendedSlot = 7;
            }
            load.y = y;
            GraphicsLoad_Run(&load);
        }
    }

    files = gOv019_PdaSpriteFiles;
    Sprite_DoNothing();
    SpriteSet_Load(&list->sprites.animationBank, &list->sprites.cellBank, list->sprites.sprites, 0,
        0, ENGINE_SUB, &files, 1, EXTENDED_PALETTE_SIZE, list->sprites.files);
    Palette_MakeGradient(colours, 0x2800, 0x76f4);
    MIi_CpuCopyFast(colours, DB_OBJ_PALETTE(0), PALETTE_SIZE);
    Palette_MakeGradient(colours, 0x2800, 0x6a82);
    MIi_CpuCopyFast(colours, DB_OBJ_PALETTE(2), PALETTE_SIZE);

    if (list->count > ROWS) {
        int row;

        for (row = 0; row < SHOWN_ROWS(list) + 1; row++) {
            Ov019_DrawListRow(list, list->entries[row].duelist, row);
        }
    } else if (list->count > 0) {
        int row;

        for (row = 0; row < SHOWN_ROWS(list); row++) {
            Ov019_DrawListRow(list, list->entries[row].duelist, row);
        }
    }
    Ov019_SetScrollBar(list);
    REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(PLANE_BG2 | PLANE_BG3);
    REG_DB_DISPCNT =
        (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(PLANE_BG2 | PLANE_BG3 | PLANE_OBJ);
    REG_BG1OFS = SCROLL_X(-16 * 13);
    REG_BG2OFS = SCROLL_X(-16 * 13);

    if (list->count > 0) {
        gOv019_Info.duelist = list->entries[0].duelist;
        gOv019_Info.duelistChanged = 1;
        gOv019_Info.x = PORTRAIT_START_X;
    } else {
        Ov019_OpenDialog(&gOv019_Dialog, DIALOG_OK, GameText_Get(TEXT_NO_DUELISTS));
    }
    return 1;
}
