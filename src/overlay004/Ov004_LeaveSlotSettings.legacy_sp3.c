#include "game/ov004_setup_state.h"
#include "game/ov004_strings.h"
#include "game/dwc_backup.h"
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
    if (gOv004_SlotSettings->outcome != SLOT_ITEM_LEFT_BUTTON) {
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
    case SLOT_ITEM_NAME:
    case SLOT_ITEM_KEY:
        Ov004_SetScreenArgs(selected, 0);
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_KEEP);
        Ov004_SetScreen(Ov004_OpenTextEntry);
        break;
    case SLOT_ITEM_ADDRESS:
    case SLOT_ITEM_SUBNET_MASK:
    case SLOT_ITEM_GATEWAY:
    case SLOT_ITEM_DNS1:
    case SLOT_ITEM_LAST: {
        /* which of the five addresses: the two DNS servers follow the gateway */
        int row = selected - SLOT_ITEM_ADDRESS;
        if (selected >= SLOT_ITEM_DNS1) {
            row -= 2;
        }
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_KEEP);
        Ov004_SetScreenArgs(row, 0);
        Ov004_SetScreen(Ov004_OpenAddressEntry);
        break;
    }
    case SLOT_ITEM_TOP_BUTTON: {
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
    case SLOT_ITEM_LEFT_BUTTON:
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_KEEP);
        Ov004_SetScreen(Ov004_OpenChangesSaved);
        break;
    case SLOT_ITEM_RIGHT_BUTTON:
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
