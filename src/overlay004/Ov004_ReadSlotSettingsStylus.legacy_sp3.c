#include "ov004_wifi.h"

int Ov004_ReadSlotSettingsStylus(void) {
    int state;

    Ov004_GetProfile();
    state = Ov004_GetTouchedSlotSettingsItem();
    if (state == SLOT_ITEM_NONE) {
        return 0;
    }
    if (Ov004_IsSlotSettingsItemEnabled(state) == 0) {
        Ov004_PlaySound(UI_SOUND_REFUSED);
        return 1;
    }
    Ov004_SetSlotSettingsItem(state);
    switch (state) {
    case SLOT_ITEM_AUTO_ADDRESS:
    case SLOT_ITEM_AUTO_ADDRESS + 1:
    case SLOT_ITEM_AUTO_DNS:
    case SLOT_ITEM_AUTO_DNS + 1:
        Ov004_LightSlotSettingsChoice();
        break;
    }
    Ov004_ChooseSlotSettingsItem(state);
    return 1;
}
