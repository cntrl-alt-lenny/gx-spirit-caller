#include "ov004_wifi.h"

void Ov004_SlideSlotSettingsUp(UiTask *task, void *arg) {
    int rem;

    Ov004_LockScrollBar();
    Ov004_HideCursor();
    if (gOv004_SlotSettingsScroll > 6) {
        gOv004_SlotSettingsScroll -= 6;
    } else {
        gOv004_SlotSettingsScroll = 0;
    }
    rem = FX_ModS32(gOv004_SlotSettingsScroll, 0x1d);
    if (rem == 0x17) {
        Ov004_DrawSlotSettings();
        return;
    }
    if (rem > 0x17) {
        gOv004_SlotSettingsScroll += 0x1d - rem;
        rem = 0;
    }
    Ov004_PlaceSlotSettingsSprites();
    if (rem != 0) {
        return;
    }
    Ov004_SetScrollPosition(gOv004_SlotSettingsScroll * 0x37 / 0x91);
    Ov004_UnlockScrollBar();
    Ov004_UpdateSlotSettingsItem();
    gOv004_SlotSettings->scrollTask = 0;
    Ov004_RemoveTask(UI_TASKS_FRAME, task);
}
