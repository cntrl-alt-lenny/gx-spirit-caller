#include "game/ov004_setup_geometry.h"
#include "game/ov004_values.h"
#include "ov004_wifi.h"
#include "ov004_setup_tables.h"

#define DISPCNT_WINDOWS 0xe000
#define DISPCNT_WINDOWS_SHIFT 13
#define BOTH_WINDOWS 3

#define ALL_LAYERS 0x1f
#define DIALOG_TASK_PRIORITY 120
#define OUTSIDE_X 256               /* right of the screen */

/* The parts the hardware's windows divide a display into. */
enum {
    WINDOW_FIRST,
    WINDOW_SECOND,
    WINDOW_SPRITES,
    WINDOW_OUTSIDE
};

/* The row of button i of the dialog in a table. */
#define BUTTON_ROW(table, i) \
    table[gOv004_SetupDialog->layout][gOv004_SetupDialogButtonSlots[gOv004_SetupDialog->layout][i]]

extern void Ov004_SetWindowPlanes(int display, u32 window, int planes, BOOL effect);

const s8 gOv004_SetupDialogKeyButtons[][2] = {
    { 1, 0 },
    { 0, -1 },
    { 1, 0 },
    { 0, -1 },
    { 1, 0 },
    { 0, 0 },
};

const u8 gOv004_SetupDialogButtonCells[][2] = {
    {27, 25}, {87, 0}, {35, 29},
    {89, 0}, {35, 29}, {0, 0},
};

const UiPoint gOv004_SetupDialogButtonSizes[5] = {
    {108, 16}, {108, 16}, {120, 16}, {120, 16},
    {120, 16},
};

const UiPoint gOv004_SetupDialogPositions[] = {
    { 11, 39 },
    { 11, 39 },
    { 4, 76 },
    { 4, 76 },
    { 4, 84 },
    { 11, 39 },
};

const UiPoint gOv004_SetupDialogTextSizes[DIALOG_LAYOUTS] = {
    { 216, 80 },
    { 216, 80 },
    { 230, 79 },
    { 230, 79 },
    { 230, 72 },
    { 218, 92 },
};

const UiPoint gOv004_SetupDialogSizes[] = {
    { 234, 114 },
    { 234, 114 },
    { 248, 112 },
    { 248, 112 },
    { 100, 112 },
    { 234, 114 },
};

const UiPoint gOv004_SetupDialogButtonPositions[][2] = {
    { { 16, 132 }, { 132, 132 } },
    { { 16, 132 }, { 132, 132 } },
    { { 9, 167 }, { 131, 167 } },
    { { 9, 167 }, { 131, 167 } },
    { { 9, 167 }, { 131, 167 } },
};

/* Makes the dialog below the screen and starts to slide it in. */
void Ov004_OpenSetupDialog(int message, int layout, BOOL dims, int index, int digit) {
    UiDialogDims dimmed = gOv004_SetupDialogDimsSecondWindow.layouts;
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
    for (i = 0; i < gOv004_SetupDialogButtonCounts.values[layout]; i++) {
        gOv004_SetupDialog->buttons[i] =
            Ov004_CreateCellSprite(UI_BOTTOM, gOv004_SetupDialogButtonCells[layout][i], 0);
        Ov004_SetSpritePosition(gOv004_SetupDialog->buttons[i], UI_WHOLE_SPRITE, OUTSIDE_X, 0);
        Ov004_SetSpritePriority(gOv004_SetupDialog->buttons[i], UI_WHOLE_SPRITE, 0);
    }
    gOv004_SetupDialog->canvas = Ov004_CreateSpriteCanvas(UI_BOTTOM, 32, 12, 1, &tiles, 0);
    gOv004_SetupDialog->label = Ov004_AllocSprite(UI_BOTTOM, tiles, 0);
    Ov004_DrawTextInBox(gOv004_SetupDialog->canvas, 0, 0, gOv004_SetupDialogTextSizes[layout].x,
                        gOv004_SetupDialogTextSizes[layout].y, UI_TEXT_COLOR,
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

void Ov004_CloseSetupDialog(void) {
    Ov004_RemoveTask(UI_TASKS_FRAME, gOv004_SetupDialog->task);
    gOv004_SetupDialog->task = Ov004_AddTask(UI_TASKS_VBLANK, Ov004_WaitBeforeSetupDialogSlidesOut,
                                             0, UI_TASK_PRIORITY);
}

int Ov004_GetSetupDialogAnswer(void) {
    return gOv004_SetupDialog->selected;
}

int Ov004_IsSetupDialogOpen(void) {
    return gOv004_SetupDialog != 0;
}

/* Darkens the screen behind the window, then slides the window in. */
void Ov004_DimBehindSetupDialog(UiTask *task, void *arg) {
    gOv004_SetupDialog->brightness--;
    Blend_UpdateBrightness(&REG_BLDCNT, gOv004_SetupDialog->brightness);
    if (gOv004_SetupDialog->brightness <= DIALOG_DIMMED) {
        Ov004_SetTaskFunc(task, Ov004_SlideSetupDialogIn);
    }
}

void Ov004_SlideSetupDialogIn(UiTask *task, void *arg) {
    int x, y;

    Ov004_GetSpritePosition(gOv004_SetupDialog->panel, 0, &x, &y);
    y -= 0xc;
    if (y > gOv004_SetupDialogPositions[gOv004_SetupDialog->layout].y) {
        Ov004_PlaceSetupDialog(y);
        return;
    }
    Ov004_PlaceSetupDialog(gOv004_SetupDialogPositions[gOv004_SetupDialog->layout].y);
    if (gOv004_SetupDialog->layout == DIALOG_TIMED) {
        gOv004_SetupDialog->task = Ov004_AddTask(UI_TASKS_FRAME, Ov004_UpdateTimedSetupDialog, 0,
                                                 UI_TASK_PRIORITY);
    } else {
        gOv004_SetupDialog->task = Ov004_AddTask(UI_TASKS_FRAME, Ov004_UpdateSetupDialog, 0,
                                                 UI_TASK_PRIORITY);
    }
    Ov004_RemoveTask(UI_TASKS_VBLANK, task);
}

/* Pick the dialog button under the stylus or bound to a key, then activate it. */
void Ov004_UpdateSetupDialog(UiTask *task, void *arg) {
    UiRect rect;
    int i;

    for (i = 0; i < gOv004_SetupDialogButtonCounts.values[gOv004_SetupDialog->layout]; i++) {
        Ov004_MakeRect(&BUTTON_ROW(gOv004_SetupDialogButtonPositions, i),
                       &gOv004_SetupDialogButtonSizes[gOv004_SetupDialog->layout], &rect);
        if (Ov004_IsRectTouched(&rect)) {
            gOv004_SetupDialog->selected = i;
            break;
        }
    }

    if (Ov004_IsKeyPressed(UI_KEY_A)) {
        gOv004_SetupDialog->selected = gOv004_SetupDialogKeyButtons[gOv004_SetupDialog->layout][0];
    }
    if (Ov004_IsKeyPressed(UI_KEY_B)) {
        gOv004_SetupDialog->selected = gOv004_SetupDialogKeyButtons[gOv004_SetupDialog->layout][1];
    }

    for (i = 0; i < gOv004_SetupDialogButtonCounts.values[gOv004_SetupDialog->layout]; i++) {
        if (i == gOv004_SetupDialog->selected) {
            Ov004_LightSetupDialogButton(i);
            return;
        }
    }
    gOv004_SetupDialog->selected = DIALOG_WAITING;
}

void Ov004_UpdateTimedSetupDialog(UiTask *task, void *arg) {
    gOv004_SetupDialog->selected = DIALOG_WAITING;
    gOv004_SetupDialog->timer++;
    if (gOv004_SetupDialog->timer < DIALOG_TIMED_FRAMES) {
        return;
    }
    Ov004_RemoveTask(UI_TASKS_FRAME, task);
    gOv004_SetupDialog->task = Ov004_AddTask(UI_TASKS_VBLANK, Ov004_WaitBeforeSetupDialogSlidesOut,
                                             0, UI_TASK_PRIORITY);
}

void Ov004_PlaceSetupDialog(int y) {
    int i;
    int top, bottom;
    UiRect rect;

    Ov004_SetSpritePosition(gOv004_SetupDialog->panel, UI_WHOLE_SPRITE,
                            gOv004_SetupDialogPositions[gOv004_SetupDialog->layout].x, y);
    Ov004_SetSpritePosition(gOv004_SetupDialog->label, UI_WHOLE_SPRITE,
                            gOv004_SetupDialogTextOffset.x +
                            gOv004_SetupDialogPositions[gOv004_SetupDialog->layout].x,
                            y + gOv004_SetupDialogTextOffset.y);
    Ov004_HideEntriesOffScreen(gOv004_SetupDialog->panel, y);
    Ov004_HideEntriesOffScreen(gOv004_SetupDialog->label, y);

    for (i = 0; i < gOv004_SetupDialogButtonCounts.values[gOv004_SetupDialog->layout]; i++) {
        Ov004_SetSpritePosition(gOv004_SetupDialog->buttons[i], UI_WHOLE_SPRITE,
                                BUTTON_ROW(gOv004_SetupDialogButtonPositions, i).x,
                                y + BUTTON_ROW(gOv004_SetupDialogButtonPositions, i).y -
                                gOv004_SetupDialogPositions[gOv004_SetupDialog->layout].y);
        Ov004_HideEntriesOffScreen(gOv004_SetupDialog->buttons[i], y);
    }

    top = y & 0xff;
    if (top >= 192) {
        top = bottom = 0;
    } else {
        bottom = top + gOv004_SetupDialogSizes[gOv004_SetupDialog->layout].y;
    }
    if (bottom > 192) {
        bottom = 192;
    }
    Ov004_SetRect(gOv004_SetupDialogPositions[gOv004_SetupDialog->layout].x, top,
                  gOv004_SetupDialogPositions[gOv004_SetupDialog->layout].x +
                  gOv004_SetupDialogSizes[gOv004_SetupDialog->layout].x, bottom, &rect);
    Ov004_SetWindowRect(UI_BOTTOM, 0, &rect);
}

/* Hides the parts below the screen. Where their y has wrapped round it is less than `top`. */
void Ov004_HideEntriesOffScreen(UiSprite *sprite, int top) {
    int x;
    int y;
    int count;
    int i;
    int attr;

    count = Ov004_GetSpriteEntryCount(sprite);
    for (i = 0; i < count; i++) {
        Ov004_GetSpritePosition(sprite, i, &x, &y);
        if (y >= top && y < UI_SCREEN_HEIGHT) {
            attr = 0;
        } else {
            attr = UI_OAM_HIDDEN;
        }
        Ov004_SetSpriteEffect(sprite, i, attr, 0);
    }
}

void Ov004_LightSetupDialogButton(int i) {
    Ov004_CopyCell(UI_BOTTOM, gOv004_SetupDialogButtonCells[gOv004_SetupDialog->layout][i] + 1,
                   Ov004_GetSpriteEntry(gOv004_SetupDialog->buttons[i], 0));
    Ov004_SetSpritePosition(gOv004_SetupDialog->buttons[i], UI_WHOLE_SPRITE,
                            BUTTON_ROW(gOv004_SetupDialogButtonPositions, i).x,
                            BUTTON_ROW(gOv004_SetupDialogButtonPositions, i).y);
    Ov004_SetSpritePriority(gOv004_SetupDialog->buttons[i], UI_WHOLE_SPRITE, 0);
}
