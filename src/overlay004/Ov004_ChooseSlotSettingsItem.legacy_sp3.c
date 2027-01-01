#include "ov004_wifi.h"

void Ov004_ChooseSlotSettingsItem(int selection) {
    int row;

    if (!Ov004_IsSlotSettingsItemEnabled(selection)) {
        Ov004_PlaySound(UI_SOUND_REFUSED);
        return;
    }

    switch (selection) {
    case SLOT_ITEM_AUTO_ADDRESS:
    case SLOT_ITEM_AUTO_ADDRESS + 1:
        Ov004_PlaySound(UI_SOUND_DECIDE);
        Ov004_ChangeAutoAddress(((selection - SLOT_ITEM_AUTO_ADDRESS) ^ 1) != 0);
        return;
    case SLOT_ITEM_AUTO_DNS:
    case SLOT_ITEM_AUTO_DNS + 1:
        Ov004_PlaySound(UI_SOUND_DECIDE);
        Ov004_ChangeAutoDns(((selection - SLOT_ITEM_AUTO_DNS) ^ 1) != 0);
        return;
    }

    gOv004_SlotSettings->outcome = selection;
    if (selection == SLOT_ITEM_TOP_BUTTON || selection == SLOT_ITEM_LEFT_BUTTON) {
        Ov004_LightSlotSettingsButton();
        if (!Ov004_AreSlotSettingsValid()) {
            Ov004_PlaySound(UI_SOUND_REFUSED);
            Ov004_OpenSetupDialog(MSG_SETTINGS_INVALID, 1, 1, -1, 0);
            Ov004_SetScreen(Ov004_HandleSlotSettingsDialogAnswer);
            return;
        }
        if (selection == SLOT_ITEM_TOP_BUTTON) {
            Ov004_PlaySound(UI_SOUND_DECIDE);
        } else {
            Ov004_PlaySound(UI_SOUND_CONFIRM);
        }
    } else if (selection == SLOT_ITEM_RIGHT_BUTTON) {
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
