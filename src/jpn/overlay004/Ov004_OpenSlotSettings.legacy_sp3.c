#include "ov004_wifi.h"

extern const signed char gOv004_ManualSetupDigitPlaces[];
extern const u8 gOv004_SlotSettingsFrameCells[][3];
extern u8 gOv004_SlotSettingsOrigin;

/* Open the manual connection settings screen. Allocates its work area, loads the graphics, shows
 * the title, the scroll bar and the text canvas, creates the sprites (with a logo when the
 * connection was set up automatically) and adds the tasks that run the screen. */
void Ov004_OpenSlotSettings(void) {
    WifiProfile *settings = Ov004_GetProfile();
    int i;

    gOv004_SlotSettings = Ov004_AllocCleared(sizeof(SlotSettings), 4);
    gOv004_SlotSettings->autoDns = settings->autoDns;
    gOv004_SlotSettings->lastButton = 12;

    Ov004_ResetSlotSettingsCursor();
    Ov004_LoadSlotSettings();
    if (gOv004_SlotSettingsOrigin == 0) {
        Ov004_OpenTopMessage(MSG_MANUAL_SETUP, gOv004_ManualSetupDigitPlaces[Ov004_GetLanguage()],
                             settings->slot + 1);
    } else {
        Ov004_OpenTopMessage(MSG_EDIT_SETTINGS, -1, 0);
    }
    Ov004_EnterStep(UI_STEP_2);
    Ov004_ShowSlotTitle();
    Ov004_CreateScrollBar(2, 0x55, 0xf1, 0x41, gOv004_SlotSettingsScroll * 55 / 145);

    gOv004_SlotSettings->canvas = Ov004_CreateDisplayCanvas(UI_BOTTOM, UI_FONT_S);
    for (i = 0; i < 7; i++) {
        gOv004_SlotSettings->frames[i] =
            Ov004_CreateCellEntry(UI_BOTTOM, gOv004_SlotSettingsFrameCells[0][1]);
    }

    switch (settings->data.status) {
    case 1:
        gOv004_SlotSettings->logo = Ov004_CreateCellEntry(UI_BOTTOM, 0x50);
        gOv004_SlotSettings->logo->priority = 3;
        break;
    case 2:
        gOv004_SlotSettings->logo = Ov004_CreateCellEntry(UI_BOTTOM, 0x51);
        gOv004_SlotSettings->logo->priority = 3;
        break;
    }

    gOv004_SlotSettings->listTask = Ov004_AddTask(UI_TASKS_VBLANK, Ov004_SendSlotSettingsScroll, 0,
                                                  110);
    gOv004_SlotSettings->task = Ov004_AddTask(UI_TASKS_FRAME, Ov004_UpdateSlotSettingsLights, 0,
                                              120);
    Ov004_DrawSlotSettings();
    Ov004_ShowSlotSettingsCursor();
    Ov004_SetScreen(Ov004_FadeInSlotSettings);
}
