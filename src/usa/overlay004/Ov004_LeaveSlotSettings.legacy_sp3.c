#include "../game/ov004_setup_state.h"
#include "../game/ov004_strings.h"
#include "../game/dwc_backup.h"
#include "ov004_wifi.h"

void Ov004_LeaveSlotSettings(void) {
    int i;
    u32 selected;

    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }

    Ov004_RemoveTaskNow(UI_TASKS_FRAME, gOv004_SlotSettings->task);
    Ov004_RemoveTaskNow(UI_TASKS_VBLANK, gOv004_SlotSettings->listTask);
    for (i = 0; i < 7; i++) {
        Ov004_FreeOamEntry(gOv004_SlotSettings->frames[i]);
    }
    if (gOv004_SlotSettings->logo != 0) {
        Ov004_FreeOamEntry(gOv004_SlotSettings->logo);
    }
    Ov004_FreeScrollBar();
    Ov004_FreeDisplayCanvas(UI_BOTTOM);
    Ov004_HideCursor();
    if (gOv004_SlotSettings->outcome != 12) {
        Ov004_CloseTopMessage();
    }
    Ov004_FreeMap();
    Ov004_FreeFile(gOv004_SlotSettings->map);
    for (i = 0; i < 2; i++) {
        Ov004_FreeFile(gOv004_SlotSettings->palettes[i]);
    }
    Ov004_LoadGraphics(gOv004_PathYbObjMainNcl4, GX_LoadOBJPltt);
    Ov004_HideLayers(UI_TOP, UI_BG0);
    Ov004_HideLayers(UI_BOTTOM, UI_SCREEN_LAYERS | UI_BG3);
    REG_BG0OFS = 0;
    REG_BG2OFS = 0;
    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0xe10;

    selected = gOv004_SlotSettings->outcome;
    switch (selected) {
    case 0:
    case 1:
        Ov004_SetScreenArgs(selected, 0);
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_KEEP);
        Ov004_SetScreen(Ov004_OpenTextEntry);
        break;
    case 4:
    case 5:
    case 6:
    case 9:
    case 10: {
        int row = selected - 4;
        if (selected >= 9) {
            row -= 2;
        }
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_KEEP);
        Ov004_SetScreenArgs(row, 0);
        Ov004_SetScreen(Ov004_OpenAddressEntry);
        break;
    }
    case 11: {
        WifiProfile *page = Ov004_GetProfile();
        page->data.subnetBits = DWCi_BACKUPlConvMaskCidr(page->subnetMask);
        if (page->autoAddress) {
            MI_CpuFill8(page->data.address, 0, sizeof(page->data.address));
            MI_CpuFill8(page->data.gateway, 0, sizeof(page->data.gateway));
            MI_CpuFill8(page->subnetMask, 0, sizeof(page->subnetMask));
            page->data.subnetBits = 0;
        }
        if (page->autoDns) {
            MI_CpuFill8(page->data.dns1, 0, sizeof(page->data.dns1) + sizeof(page->data.dns2));
        }
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_KEEP);
        Ov004_SetScreenArgs(0, 0);
        Ov004_SetScreen(Ov004_OpenConnectionTest);
        break;
    }
    case 12:
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_KEEP);
        Ov004_SetScreen(Ov004_OpenChangesSaved);
        break;
    case 13:
        if (gOv004_SlotSettingsOrigin == 0) {
            Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_OPEN);
            Ov004_SetScreen(Ov004_OpenConnectionMenu);
        } else {
            Ov004_LoadProfile(Ov004_GetProfile()->slot);
            Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
            Ov004_SetScreen(Ov004_OpenSlotMenu);
        }
        break;
    }
    Ov004_FreeAndClear(&gOv004_SlotSettings);
}
