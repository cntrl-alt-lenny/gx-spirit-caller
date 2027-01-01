#include "ov004_wifi.h"

#define SLIDE_STEP 6                /* pixels in a frame */

void Ov004_SlideSlotSettingsUp(UiTask *task, void *arg) {
    int rem;

    Ov004_LockScrollBar();
    Ov004_HideCursor();
    if (gOv004_SlotSettingsScroll > SLIDE_STEP) {
        gOv004_SlotSettingsScroll -= SLIDE_STEP;
    } else {
        gOv004_SlotSettingsScroll = 0;
    }
    rem = FX_ModS32(gOv004_SlotSettingsScroll, SLOT_ROW_HEIGHT);
    if (rem == SLOT_ROW_HEIGHT - SLIDE_STEP) {
        Ov004_DrawSlotSettings();
        return;
    }
    if (rem > SLOT_ROW_HEIGHT - SLIDE_STEP) {
        gOv004_SlotSettingsScroll += SLOT_ROW_HEIGHT - rem;
        rem = 0;
    }
    Ov004_PlaceSlotSettingsSprites();
    if (rem != 0) {
        return;
    }
    Ov004_SetScrollPosition(gOv004_SlotSettingsScroll * 55 / SLOT_SCROLL_END);
    Ov004_UnlockScrollBar();
    Ov004_UpdateSlotSettingsItem();
    gOv004_SlotSettings->scrollTask = 0;
    Ov004_RemoveTask(UI_TASKS_FRAME, task);
}
