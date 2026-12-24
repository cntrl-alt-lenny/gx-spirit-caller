#include "ov004_wifi.h"

int Ov004_ReadSlotSettingsStylus(void) {
    int state;

    Ov004_GetProfile();
    state = Ov004_GetTouchedSlotSettingsItem();
    if (state == 0xe) {
        return 0;
    }
    if (Ov004_IsSlotSettingsItemEnabled(state) == 0) {
        Ov004_PlaySound(UI_SOUND_REFUSED);
        return 1;
    }
    Ov004_SetSlotSettingsItem(state);
    switch (state) {
    case 2:
    case 3:
    case 7:
    case 8:
        Ov004_LightSlotSettingsChoice();
        break;
    }
    Ov004_ChooseSlotSettingsItem(state);
    return 1;
}
