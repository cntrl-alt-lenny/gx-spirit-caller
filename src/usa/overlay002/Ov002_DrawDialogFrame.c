#include "../game/ov002_dialog.h"
#include "../game/scene2d.h"

#include <nitro/mi.h>
#include <nitro/g2.h>

extern char gOv002_RemainingLevelFramePath[];
extern char gOv002_ResultDialogBasePath[];
extern char gOv002_NegativeModeDialogFramePath[];
extern char gOv002_DialogFramePath[];

/* Load the frame picture for the dialog's mode. The frames that are built from rows get the given
 * height: one top row, rows - 2 middle rows and one bottom row. */
void Ov002_DrawDialogFrame(Ov002Dialog *dialog, int rows) {
    BackgroundLoad load;
    int direct = 0;
    int paletteSlot;
    int tileOffset = 0xdc40;
    char *path;

    GraphicsLoad_Init(&load);
    switch (dialog->mode) {
    case PROMPT_REMAINING_LEVEL:
        paletteSlot = 2;
        dialog->height = 2;
        path = gOv002_RemainingLevelFramePath;
        break;
    case PROMPT_RESULT:
        dialog->height = 0x16;
        path = gOv002_ResultDialogBasePath;
        paletteSlot = 7;
        direct = 1;
        break;
    default:
        if (dialog->mode < 0) {
            dialog->height = 0x15;
            path = gOv002_NegativeModeDialogFramePath;
            paletteSlot = 6;
            tileOffset = 0x1040;
            direct = 1;
        } else {
            path = gOv002_DialogFramePath;
            paletteSlot = 3;
        }
    }
    load.file = File_Load(path, 4, 0);
    load.layer = LAYER_DB_BG3;
    load.map = direct ? 0 : (int)dialog->frameRows[0];
    load.tileOffset = tileOffset;
    load.extendedSlot = 7;
    load.paletteOffset = paletteSlot << 9;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);
    if (direct) {
        return;
    }
    if (dialog->mode == PROMPT_REMAINING_LEVEL) {
        MIi_CpuCopyFast(dialog->frameRows[0], (int *)G2S_GetBG3ScrPtr(), 0x80);
        return;
    }
    {
        int middleRows;
        int i;
        int dest;
        dialog->height = rows;
        MIi_CpuCopyFast(dialog->frameRows[0], (int *)G2S_GetBG3ScrPtr(), 0x40);
        middleRows = rows - 2;
        i = 0;
        for (; i < middleRows; i++) {
            dest = (char *)G2S_GetBG3ScrPtr() + ((i + 1) << 6);
            MIi_CpuCopyFast(dialog->frameRows[1], (int *)dest, 0x40);
        }
        dest = (char *)G2S_GetBG3ScrPtr() + ((i + 1) << 6);
        MIi_CpuCopyFast(dialog->frameRows[2], (int *)dest, 0x40);
    }
}
