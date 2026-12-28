#include "ov004_wifi.h"

#define DISPCNT_WINDOWS 0xe000
#define DISPCNT_WINDOWS_SHIFT 13
#define BOTH_WINDOWS 3

#define ALL_LAYERS 0x1f
#define DIALOG_LAYOUTS 5
#define DIALOG_TASK_PRIORITY 120
#define OUTSIDE_X 256               /* right of the screen */

/* The parts the hardware's windows divide a display into. */
enum {
    WINDOW_FIRST,
    WINDOW_SECOND,
    WINDOW_SPRITES,
    WINDOW_OUTSIDE
};

typedef struct {
    u8 dimmed[DIALOG_LAYOUTS + 1];
} DialogDims;

extern const DialogDims gOv004_SetupDialogDimsSecondWindow; /* the second window dims too */
extern const u8 gOv004_SetupDialogCells[DIALOG_LAYOUTS];          /* cells of the window */
extern const u8 gOv004_SetupDialogButtonCounts[DIALOG_LAYOUTS];          /* number of buttons */
extern const u8 gOv004_SetupDialogButtonCells[][DIALOG_BUTTONS];      /* cells of the buttons */
extern const UiPoint gOv004_SetupDialogTextSizes[DIALOG_LAYOUTS];     /* size of the text */
/* Its height by its own symbol: check_references.py refuses base + offset. */
extern const UiPointColumn gOv004_SetupDialogTextHeights[DIALOG_LAYOUTS];
extern const UiRect gOv004_SetupDialogSecondWindow;                    /* the second window */

/* Layers seen in a part of the display, and whether the colour effect works there. */
extern void Ov004_SetWindowPlanes(int display, u32 window, int planes, BOOL effect);

/* Makes the dialog below the screen and starts to slide it in. */
void Ov004_OpenSetupDialog(int message, int layout, BOOL dims, int index, int digit) {
    DialogDims dimmed = gOv004_SetupDialogDimsSecondWindow;
    const u16 *text = Ov004_GetMessageWithDigit(gOv004_Messages, message, index, digit);
    int tiles;
    int i;

    gOv004_SetupDialog = Ov004_AllocCleared(sizeof(Dialog), 4);
    gOv004_SetupDialog->layout = layout;
    gOv004_SetupDialog->selected = DIALOG_OPENING;
    gOv004_SetupDialog->dims = dims;
    G2x_SetPlaneBrightness(&REG_BLDCNT, ALL_LAYERS, 0);
    gOv004_SetupDialog->panel = Ov004_CreateCellSprite(UI_BOTTOM, gOv004_SetupDialogCells[layout],
                                                       0);
    Ov004_SetSpritePosition(gOv004_SetupDialog->panel, UI_WHOLE_SPRITE, OUTSIDE_X, 0);
    Ov004_SetSpritePriority(gOv004_SetupDialog->panel, UI_WHOLE_SPRITE, 0);
    for (i = 0; i < gOv004_SetupDialogButtonCounts[layout]; i++) {
        gOv004_SetupDialog->buttons[i] =
            Ov004_CreateCellSprite(UI_BOTTOM, gOv004_SetupDialogButtonCells[layout][i], 0);
        Ov004_SetSpritePosition(gOv004_SetupDialog->buttons[i], UI_WHOLE_SPRITE, OUTSIDE_X, 0);
        Ov004_SetSpritePriority(gOv004_SetupDialog->buttons[i], UI_WHOLE_SPRITE, 0);
    }
    gOv004_SetupDialog->canvas = Ov004_CreateSpriteCanvas(UI_BOTTOM, 32, 12, 1, &tiles, 0);
    gOv004_SetupDialog->label = Ov004_AllocSprite(UI_BOTTOM, tiles, 0);
    Ov004_DrawTextInBox(gOv004_SetupDialog->canvas, 0, 0, gOv004_SetupDialogTextSizes[layout].x,
                        gOv004_SetupDialogTextHeights[layout][0], UI_TEXT_COLOR,
                        Ov004_GetTextFlags(), text);
    Ov004_ArrangeCanvasSprite(gOv004_SetupDialog->canvas, OUTSIDE_X, 0, gOv004_SetupDialog->label,
                              0);
    Ov004_SetWindowPlanes(UI_BOTTOM, WINDOW_FIRST, ALL_LAYERS, FALSE);
    Ov004_SetWindowPlanes(UI_BOTTOM, WINDOW_SECOND, ALL_LAYERS,
                          dimmed.dimmed[gOv004_SetupDialog->layout]);
    Ov004_SetWindowPlanes(UI_BOTTOM, WINDOW_OUTSIDE, ALL_LAYERS, TRUE);
    Ov004_SetWindowRect(UI_BOTTOM, 1, &gOv004_SetupDialogSecondWindow);
    Ov004_PlaceSetupDialog(UI_SCREEN_HEIGHT);
    REG_DISPCNT = REG_DISPCNT & ~DISPCNT_WINDOWS | BOTH_WINDOWS << DISPCNT_WINDOWS_SHIFT;
    if (dims) {
        gOv004_SetupDialog->task = Ov004_AddTask(UI_TASKS_VBLANK, Ov004_DimBehindSetupDialog, 0,
                                                 DIALOG_TASK_PRIORITY);
    } else {
        gOv004_SetupDialog->task = Ov004_AddTask(UI_TASKS_VBLANK, Ov004_SlideSetupDialogIn, 0,
                                                 DIALOG_TASK_PRIORITY);
    }
}
