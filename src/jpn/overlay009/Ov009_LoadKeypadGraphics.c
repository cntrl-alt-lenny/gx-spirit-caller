#include "../game/ov009_core.h"

/* Loads the background, the border of the dialog and the sprites of the touch screen. */
int Ov009_LoadKeypadGraphics(Keypad *keypad) {
    BackgroundLoad load;
    SpriteFiles files;

    func_0201d428(&load);
    load.file = func_02006bf0(gOv009_PathBgBackground, 4, 0);
    load.tileOffset = 0;
    load.layer = LAYER_DB_BG3;
    load.useExtendedPalette = 0;
    load.paletteOffset = 0;
    load.map = 0;
    func_0201e564(&load);
    Task_Invoke(load.file);

    func_0201d428(&load);
    load.file = func_02006bf0(gOv009_PathDialogBase01, 4, 0);
    load.layer = LAYER_DB_BG1;
    load.useExtendedPalette = 0;
    load.tileOffset = 0x15e * 0x20;
    load.paletteOffset = 8 * PALETTE_SIZE;
    load.map = -1;
    func_0201e564(&load);
    Task_Invoke(load.file);

    func_0201d428(&load);
    load.file = func_02006bf0(gOv009_PathObjNumDp, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.useExtendedPalette = 0;
    load.tileOffset = 0;
    load.paletteOffset = 0;
    func_0201e564(&load);
    Task_Invoke(load.file);

    func_0201d428(&load);
    load.file = func_02006bf0(gOv009_PathCursorSita, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.useExtendedPalette = 0;
    load.tileOffset = 0x600;
    load.paletteOffset = PALETTE_SIZE;
    func_0201e564(&load);
    Task_Invoke(load.file);

    func_0201d428(&load);
    load.file = func_02006bf0(gOv009_PathDialogUnite01, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.useExtendedPalette = 0;
    load.tileOffset = 0x1600;
    load.paletteOffset = 2 * PALETTE_SIZE;
    func_0201e564(&load);
    Task_Invoke(load.file);

    files = gOv009_KeypadFiles;
    func_0201e78c();
    func_0201ef3c(&keypad->animationBank, &keypad->cellBank, &keypad->animation, 0x2200, 0,
        VRAM_2D_SUB, &files, 1, 16 * PALETTE_SIZE, keypad->files);
    return 1;
}
