#include "../game/ov009_core.h"

/* Loads the background, the border of the dialog and the sprites of the touch screen. */
int Ov009_LoadKeypadGraphics(Keypad *keypad) {
    GraphicsLoadRequest load;
    SpriteFiles files;

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv009_PathBgBackground, 4, 0);
    load.tileOffset = 0;
    load.layer = LAYER_DB_BG3;
    load.useExtendedPalette = 0;
    load.paletteOffset = 0;
    load.map = 0;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv009_PathDialogBase01, 4, 0);
    load.layer = LAYER_DB_BG1;
    load.useExtendedPalette = 0;
    load.tileOffset = 0x15e * 0x20;
    load.paletteOffset = 8 * PALETTE_SIZE;
    load.map = -1;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv009_PathObjNumDp, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.useExtendedPalette = 0;
    load.tileOffset = 0;
    load.paletteOffset = 0;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv009_PathCursorSita, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.useExtendedPalette = 0;
    load.tileOffset = 0x600;
    load.paletteOffset = PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv009_PathDialogUnite01, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.useExtendedPalette = 0;
    load.tileOffset = 0x1600;
    load.paletteOffset = 2 * PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    files = gOv009_KeypadFiles;
    Sprite_DoNothing();
    SpriteSet_Load(&keypad->animationBank, &keypad->cellBank, &keypad->animation, 0x2200, 0,
        VRAM_2D_SUB, &files, 1, 16 * PALETTE_SIZE, keypad->files);
    return 1;
}
