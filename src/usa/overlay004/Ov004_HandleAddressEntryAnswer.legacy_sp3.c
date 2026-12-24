#include "ov004_wifi.h"

void Ov004_HandleAddressEntryAnswer(void) {
    if (Ov004_IsNumberPadOpen() != 0) {
        return;
    }
    if (gOv004_AddressEntry->outcome == 0) {
        Ov004_SetScreen(Ov004_LeaveAddressEntry);
    } else if (gOv004_AddressEntry->outcome == 2) {
        Ov004_OpenSetupDialog(MSG_SETTINGS_INVALID, 3, 1, -1, 0);
        Ov004_SetScreen(Ov004_HandleInvalidAddressDialogAnswer);
    } else {
        Ov004_OpenSetupDialog(MSG_SETTINGS_CORRECT_ASK, 2, 1, -1, 0);
        Ov004_SetScreen(Ov004_HandleAddressEntryQuestionAnswer);
    }
}
