#include "game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_LeaveAccessPoints(void) {
    int i;

    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    if (Ov004_IsButtonBarNotClosing() == 0) {
        return;
    }

    Ov004_RemoveTaskNow(UI_TASKS_VBLANK, gOv004_AccessPoints->task);
    for (i = 0; i < 5; i++) {
        if (gOv004_AccessPoints->security[i] != 0) {
            Ov004_FreeOamEntry(gOv004_AccessPoints->security[i]);
        }
        if (gOv004_AccessPoints->signal[i] != 0) {
            Ov004_FreeOamEntry(gOv004_AccessPoints->signal[i]);
        }
    }
    Ov004_FreeCanvas(gOv004_AccessPoints->canvas);
    Ov004_FreeScrollBar();
    Ov004_HideCursor();
    Ov004_CloseTopMessage();
    Ov004_FreeMap();
    Ov004_FreeFile(gOv004_AccessPoints->map);
    Ov004_FreeFile(gOv004_AccessPoints->litPalettes);
    Ov004_HideLayers(UI_TOP, UI_BG0);
    Ov004_HideLayers(UI_BOTTOM, UI_SCREEN_LAYERS | UI_BG3);
    REG_BG0OFS = 0;
    REG_BG2OFS = 0;

    if (gOv004_AccessPoints->confirmed == 0) {
        Ov004_FreeNetworks();
        Ov004_LoadProfile(Ov004_GetProfile()->slot);
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_KEEP);
        Ov004_SetScreen(Ov004_OpenSlotMenu);
    } else if (gOv004_AccessPointCursor == 4) {
        Ov004_FreeNetworks();
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenAccessPointSearch);
    } else {
        Ov004_SetNetworkName(&gOv004_AccessPoints->networks[gOv004_AccessPoints->selected]);
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_KEEP);
        if (gOv004_AccessPoints->networks[gOv004_AccessPoints->selected].security != 0) {
            Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
            Ov004_SetScreenArgs(1, 1);
            Ov004_SetScreen(Ov004_OpenTextEntry);
        } else {
            Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
            Ov004_SetScreenArgs(0, 1);
            Ov004_SetScreen(Ov004_OpenSettingsSaved);
        }
    }
    Ov004_FreeAndClear(&gOv004_AccessPoints);
}
