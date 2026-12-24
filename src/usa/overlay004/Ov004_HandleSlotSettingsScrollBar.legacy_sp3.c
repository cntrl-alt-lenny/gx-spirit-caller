#include "ov004_wifi.h"

/* Handle the scroll bar of the manual connection settings screen. Dragging the bar moves the list
 * to the matching position, letting go snaps it to a whole line, and the arrow buttons start a task
 * that scrolls by one line, with an error sound at either end of the list. */
void Ov004_HandleSlotSettingsScrollBar(void) {
    int offset;

    if (gOv004_SlotSettings->scrollTask != 0) {
        return;
    }
    if (gOv004_SlotSettings->dragDelay != 0) {
        gOv004_SlotSettings->dragDelay--;
    }

    switch (Ov004_GetScrollEvent()) {
    case 0:
        break;
    case 1:
        gOv004_SlotSettings->dragging = 1;
        break;
    case 2:
        if (gOv004_SlotSettings->dragDelay != 0) {
            break;
        }
        Ov004_HideCursor();
        gOv004_SlotSettingsScroll = Ov004_GetScrollPosition() * 145 / 55;
        Ov004_DrawSlotSettings();
        gOv004_SlotSettings->dragDelay = 4;
        break;
    case 3:
        gOv004_SlotSettings->dragging = 0;
        gOv004_SlotSettingsScroll = Ov004_GetScrollPosition() * 145 / 55;
        Ov004_PlaySound(UI_SOUND_SCROLL);
        Ov004_DrawSlotSettings();
        offset = FX_ModS32(gOv004_SlotSettingsScroll, 29);
        if (offset == 0) {
            Ov004_UpdateSlotSettingsItem();
        } else if (offset < 16) {
            gOv004_SlotSettings->scrollTask =
                Ov004_AddTask(UI_TASKS_FRAME, Ov004_SlideSlotSettingsUp, 0, UI_TASK_PRIORITY);
        } else {
            gOv004_SlotSettings->scrollTask =
                Ov004_AddTask(UI_TASKS_FRAME, Ov004_SlideSlotSettingsDown, 0, UI_TASK_PRIORITY);
        }
        break;
    case 4:
        if (gOv004_SlotSettingsScroll == 0) {
            if (gOv004_SlotSettings->atEnd == 0) {
                Ov004_PlaySound(UI_SOUND_REFUSED);
                gOv004_SlotSettings->atEnd = 1;
            }
        } else {
            Ov004_PlaySound(UI_SOUND_SCROLL);
            gOv004_SlotSettings->scrollTask =
                Ov004_AddTask(UI_TASKS_FRAME, Ov004_SlideSlotSettingsUp, 0, UI_TASK_PRIORITY);
        }
        break;
    case 6:
        if (gOv004_SlotSettingsScroll == 145) {
            if (gOv004_SlotSettings->atEnd == 0) {
                Ov004_PlaySound(UI_SOUND_REFUSED);
                gOv004_SlotSettings->atEnd = 1;
            }
        } else {
            Ov004_PlaySound(UI_SOUND_SCROLL);
            gOv004_SlotSettings->scrollTask =
                Ov004_AddTask(UI_TASKS_FRAME, Ov004_SlideSlotSettingsDown, 0, UI_TASK_PRIORITY);
        }
        break;
    case 5:
    case 7:
        gOv004_SlotSettings->atEnd = 0;
        break;
    }
}
