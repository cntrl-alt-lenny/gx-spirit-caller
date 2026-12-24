#include "ov004_wifi.h"

extern const s8 gOv004_EraseSlotDigitPlaces[];

/* Acts on what was chosen on the menu of connections. */
void Ov004_HandleConnectionMenuAnswer(void) {
    switch (Ov004_GetBarResult()) {
    case 0:
        switch (Ov004_GetStartMode()) {
        case 0:
            Ov004_PlaySound(UI_SOUND_BACK);
            gOv004_ConnectionMenu->outcome = 2;
            break;
        case 1:
            Ov004_LockButtonBar();
            Ov004_SetScreen(Ov004_FadeOutProgram);
            return;
        }
        break;
    case 1:
        gOv004_ConnectionMenu->outcome = 1;
        if (gOv004_ConnectionMenuItem >= SLOT_CURSOR_ERASE) {
            int slot = gOv004_ConnectionMenuItem - SLOT_CURSOR_ERASE;

            if (Ov004_GetSlotStatus(slot) == PROFILE_EMPTY) {
                Ov004_PlaySound(UI_SOUND_REFUSED);
                Ov004_SetBarResult(-1);
                return;
            }
            Ov004_PlaySound(UI_SOUND_DECIDE);
            Ov004_OpenSetupDialog(MSG_ERASE_SLOT_ASK, 0, 1,
                                  gOv004_EraseSlotDigitPlaces[Ov004_GetLanguage()], slot + 1);
            Ov004_LightEraseSlotButton();
            Ov004_LockButtonBar();
            Ov004_SetScreen(Ov004_HandleEraseSlotDialogAnswer);
            return;
        }
        if (gOv004_ConnectionMenuItem <= 2) {
            Ov004_LoadProfile(gOv004_ConnectionMenuItem);
        }
        Ov004_PlaySound(UI_SOUND_DECIDE);
        Ov004_LightConnectionMenuChoice();
        break;
    default:
        return;
    }
    Ov004_SetScreen(Ov004_CloseConnectionMenu);
}
