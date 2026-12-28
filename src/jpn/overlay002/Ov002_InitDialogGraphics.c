#include "../game/ov002_dialog.h"
#include "../game/scene2d.h"

extern void *gOv002_DialogBasePaths[6];    /* one path is there twice */
extern char gOv002_DialogSpritesPath[], gOv002_DialogTextColoursPath[];

/* Closes the dialogue and loads its graphics. Of the files in the table only the palettes
 * are loaded, for both layers. */
void Ov002_InitDialogGraphics(Ov002Dialog *dialog) {
    GraphicsLoadRequest background, sprites, shared;
    u32 i;
    int j;
    void *file;

    dialog->active = 0;
    dialog->entries = 0;
    dialog->cardIds = 0;
    dialog->options = 0;
    for (j = 0; j < 3; j++) {
        dialog->buttons[j].active = 0;
        dialog->buttons[j].pressTicks = 0;
    }
    for (i = 0; i < 6; i++) {
        GraphicsLoad_Init(&background);
        background.file = File_Load(gOv002_DialogBasePaths[i], 4, 0);
        background.layer = LAYER_DB_BG3;
        background.extendedSlot = 3;
        background.map = -1;
        background.tileOffset = -1;
        background.paletteOffset = (i + 2) * EXTENDED_PALETTE_SIZE;
        background.useExtendedPalette = 1;
        GraphicsLoad_Run(&background);
        background.layer = LAYER_DB_BG2;
        background.paletteOffset = (i + 2) * EXTENDED_PALETTE_SIZE;
        background.extendedSlot = 2;
        GraphicsLoad_Run(&background);
        Task_Invoke(background.file);
    }
    file = File_Load(gOv002_DialogSpritesPath, 4, 0);
    GraphicsLoad_Init(&sprites);
    sprites.file = file;
    sprites.layer = LAYER_DB_OBJ;
    sprites.tileOffset = -1;
    sprites.useExtendedPalette = 1;
    sprites.paletteOffset = 5 * EXTENDED_PALETTE_SIZE;
    GraphicsLoad_Run(&sprites);
    Task_Invoke(file);
    GraphicsLoad_Init(&shared);
    shared.file = File_Load(gOv002_DialogTextColoursPath, 4, 0);
    shared.layer = LAYER_DB_BG2;
    shared.map = -1;
    shared.tileOffset = -1;
    shared.extendedSlot = 2;
    shared.paletteOffset = 0;
    shared.useExtendedPalette = 1;
    GraphicsLoad_Run(&shared);
    shared.layer = LAYER_DB_OBJ;
    shared.extendedSlot = 0;
    shared.paletteOffset = 6 * EXTENDED_PALETTE_SIZE;
    GraphicsLoad_Run(&shared);
    Task_Invoke(shared.file);
    GXS_LoadBGPltt(gTextPalette, 0, PALETTE_SIZE);
}
