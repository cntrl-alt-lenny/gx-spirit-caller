#include "../game/ov004_core.h"

extern char gOv004_PathDialogBase01[];
extern char gOv004_PathDialogUnite01[];

/* Loads the frame and the buttons. The dialog stays closed. */
int Ov004_LoadDialog(Dialog *dialog) {
    volatile u16 *frameControl = &REG_DB_BG1CNT;
    volatile u16 *textControl = &REG_DB_BG0CNT;

    *frameControl = (*frameControl & BGCNT_KEEP) | BG_MAP(2) | BG_TILES(6) | BG_HEIGHT_512;
    *frameControl = (*frameControl & ~BGCNT_PRIORITY) | 1;
    *textControl = (*textControl & BGCNT_KEEP) | BG_MAP(0) | BG_TILES(6) | BG_HEIGHT_512;
    *textControl = *textControl & ~BGCNT_PRIORITY;
    {
        GraphicsLoadRequest load;
        int paletteOffset = 2 * PALETTE_SIZE;

        GraphicsLoad_Init(&load);
        load.file = File_Load(gOv004_PathDialogBase01, 4, 0);
        load.tileOffset = DIALOG_FRAME_TILES;
        load.layer = LAYER_DB_BG1;
        load.useExtendedPalette = 0;
        load.paletteOffset = paletteOffset;
        load.map = paletteOffset - 2 * PALETTE_SIZE - 1;
        GraphicsLoad_Run(&load);
        Memory_Free(load.file);
        {
            int zero = 0;

            GraphicsLoad_Init(&load);
            load.file = File_Load(gOv004_PathDialogUnite01, 4, 0);
            load.layer = LAYER_DB_OBJ;
            load.tileOffset = zero;
            load.paletteOffset = zero;
            load.useExtendedPalette = 0;
            GraphicsLoad_Run(&load);
            Memory_Free(load.file);
        }
    }
    MIi_CpuCopyFast(gTextPalette, DB_BG_PALETTE(3), PALETTE_SIZE);
    dialog->flags = 0;
    return 1;
}
