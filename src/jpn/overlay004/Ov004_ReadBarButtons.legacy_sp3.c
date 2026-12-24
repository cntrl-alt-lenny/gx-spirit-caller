#include "ov004_wifi.h"

extern const UiPointColumn gOv004_BarButtonTops[BAR_BUTTONS];
extern const UiPoint gOv004_BarButtonSize;

/* Looks for a button of the bar touched with the stylus. The answer stands for one frame. */
void Ov004_ReadBarButtons(UiTask *task, void *arg) {
    UiRect rect;
    int count = gOv004_BarButtonCounts[gOv004_ButtonBar->layout];
    int i;

    if (!gOv004_ButtonBar->locked) {
        if (gOv004_ButtonBar->result != UI_BAR_NONE) {
            return;
        }
        for (i = 0; i < count; i++) {
            Ov004_MakeRect(
                &gOv004_BarButtonCorners[gOv004_BarButtonPlaces[gOv004_ButtonBar->layout][i]],
                &gOv004_BarButtonSize, &rect);
            if (Ov004_IsRectTouched(&rect)) {
                int cell;

                if (gOv004_ButtonBar->task) {
                    break;
                }
                cell = gOv004_BarButtonCells[gOv004_ButtonBar->layout][i] + 1;
                Ov004_CopyCell(UI_BOTTOM, cell, Ov004_GetSpriteEntry(gOv004_ButtonBar->buttons[i],
                                                                     0));
                Ov004_SetSpritePosition(
                    gOv004_ButtonBar->buttons[i], UI_WHOLE_SPRITE,
                    gOv004_BarButtonCorners[gOv004_BarButtonPlaces[gOv004_ButtonBar->layout][i]].x,
                    gOv004_BarButtonTops[gOv004_BarButtonPlaces[gOv004_ButtonBar->layout][i]][0]);
                Ov004_SetSpritePriority(gOv004_ButtonBar->buttons[i], UI_WHOLE_SPRITE, 1);
                gOv004_ButtonBar->task = Ov004_AddTask(UI_TASKS_FRAME, Ov004_ReleaseBarButton, 0,
                                                       110);
                gOv004_ButtonBar->result = i;
                return;
            }
        }
    }
    gOv004_ButtonBar->result = UI_BAR_NONE;
}
