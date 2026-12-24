#include "ov004_wifi.h"

extern const u8 gOv004_SlotSettingsItemLines[];

void Ov004_ChooseSlotSettingsItem(int selection) {
    int row;

    if (!Ov004_IsSlotSettingsItemEnabled(selection)) {
        Ov004_PlaySound(UI_SOUND_REFUSED);
        return;
    }

    switch (selection) {
    case 2:
    case 3:
        Ov004_PlaySound(UI_SOUND_DECIDE);
        Ov004_ChangeAutoAddress(((selection - 2) ^ 1) != 0);
        return;
    case 7:
    case 8:
        Ov004_PlaySound(UI_SOUND_DECIDE);
        Ov004_ChangeAutoDns(((selection - 7) ^ 1) != 0);
        return;
    }

    gOv004_SlotSettings->outcome = selection;
    if (selection == 11 || selection == 12) {
        Ov004_LightSlotSettingsButton();
        if (!Ov004_AreSlotSettingsValid()) {
            Ov004_PlaySound(UI_SOUND_REFUSED);
            Ov004_OpenSetupDialog(MSG_SETTINGS_INVALID, 1, 1, -1, 0);
            Ov004_SetScreen(Ov004_HandleSlotSettingsDialogAnswer);
            return;
        }
        if (selection == 11) {
            Ov004_PlaySound(UI_SOUND_DECIDE);
        } else {
            Ov004_PlaySound(UI_SOUND_CONFIRM);
        }
    } else if (selection == 13) {
        Ov004_LightSlotSettingsButton();
        Ov004_PlaySound(UI_SOUND_BACK);
    } else {
        Ov004_PlaySound(UI_SOUND_DECIDE);
        row = Ov004_GetSlotSettingsRow(gOv004_SlotSettingsItemLines[selection]);
        Ov004_SetSlotSettingsFrame(0, 1, row);
        Ov004_PlaceSlotSettingsSprites();
    }

    Ov004_LockScrollBar();
    Ov004_SetScreen(Ov004_CloseSlotSettings);
}
