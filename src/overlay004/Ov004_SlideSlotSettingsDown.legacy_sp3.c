#include "ov004_wifi.h"

void Ov004_SlideSlotSettingsDown(UiTask *task, void *arg) {
    int rem;

    Ov004_LockScrollBar();
    Ov004_HideCursor();
    gOv004_SlotSettingsScroll += 6;
    rem = FX_ModS32(gOv004_SlotSettingsScroll, 29);
    if (rem >= 6) {
        Ov004_PlaceSlotSettingsSprites();
        return;
    }
    gOv004_SlotSettingsScroll -= rem;
    Ov004_DrawSlotSettings();
    Ov004_SetScrollPosition(gOv004_SlotSettingsScroll * 55 / 145);
    Ov004_UnlockScrollBar();
    Ov004_UpdateSlotSettingsItem();
    gOv004_SlotSettings->scrollTask = 0;
    Ov004_RemoveTask(UI_TASKS_FRAME, task);
}
