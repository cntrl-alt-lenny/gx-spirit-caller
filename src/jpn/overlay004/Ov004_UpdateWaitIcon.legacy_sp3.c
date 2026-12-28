#include "ov004_wifi.h"

#define WAIT_CELLS 8
#define WAIT_FRAMES 5       /* that a cell stays */

/* Task: turns the dots. */
void Ov004_UpdateWaitIcon(UiTask *task, void *arg) {
    int cell;

    gOv004_WaitIcon->frame = FX_ModS32(gOv004_WaitIcon->frame + 1, WAIT_FRAMES * WAIT_CELLS);
    cell = FX_DivS32(gOv004_WaitIcon->frame, WAIT_FRAMES) + UI_CELL_WAIT;
    Ov004_CopyCell(UI_BOTTOM, cell, gOv004_WaitIcon->oam);
    UiOam_SetPriority(gOv004_WaitIcon->oam, 1);
    UiOam_SetPalette(gOv004_WaitIcon->oam, 0, gOv004_WaitIconPalettes.values[gOv004_WaitIcon->type]);
    UiOam_SetPosition(gOv004_WaitIcon->oam, gOv004_WaitIconPosition.x, gOv004_WaitIconPosition.y);
}
