#include "../game/ov016_core.h"

/* Loads the lower screen of the roster: a plate for each row, the sprites, and the first rows. */
void Ov016_LoadRosterGraphics(Roster *roster) {
    GraphicsLoadRequest load;
    SpriteFiles files;
    u16 colours[16];
    FriendMenuData *data = &gOv016_SceneState;
    int i, y;

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv016_PathTomodatiBarBg, 4, 0);
    load.tileOffset = 0x5700;
    load.paletteOffset = 0;
    load.layer = LAYER_DB_BG3;
    load.useExtendedPalette = 1;
    load.extendedSlot = 7;
    load.left = 0;
    load.top = 0;
    load.right = 32;
    load.bottom = 18;
    load.useArea = 1;
    load.y = 1;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv016_PathTomodatiBar, 4, 0);
    load.layer = LAYER_DB_BG2;
    load.tileOffset = 0x5b80;
    load.paletteOffset = 0;
    load.useExtendedPalette = 1;
    load.extendedSlot = 2;
    load.left = 0;
    load.top = 0;
    load.right = 28;
    load.bottom = 3;
    load.useArea = 1;
    for (i = 0, y = 1; i < SHOWN_ROWS(roster); y += 3, i++) {
        if (i > 0) {
            load.extendedSlot = 7;  /* the palette is there already */
        }
        load.y = y;
        GraphicsLoad_Run(&load);
    }
    Memory_Free(load.file);

    files = gOv016_PdaSpriteFiles;
    Ov016_LoadSprites(&gOv016_Menu, &files);
    /* y holds a pointer here; with a variable of its own the registers are others. */
    if (roster->count > ROWS) {
        char *buffer, *name;

        name = gOv016_NameBuffer;
        buffer = gOv016_TextBuffer;
        for (i = 0, y = (int)data->friends; i < SHOWN_ROWS(roster) + 1; y += sizeof(Friend), i++) {
            Ov016_DrawRosterRow(roster, (Friend *)y, i, buffer, name);
        }
    } else {
        char *buffer, *name;

        name = gOv016_NameBuffer;
        buffer = gOv016_TextBuffer;
        for (i = 0, y = (int)data->friends; i < SHOWN_ROWS(roster); y += sizeof(Friend), i++) {
            Ov016_DrawRosterRow(roster, (Friend *)y, i, buffer, name);
        }
    }
    Palette_MakeGradient(colours, 0x2800, 0x76f4);
    MIi_CpuCopyFast(colours, DB_OBJ_PALETTE(5), PALETTE_SIZE);
}
