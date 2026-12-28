#include "ov004_wifi.h"
#include "ov004_setup_tables.h"

void Ov004_FinishAddressEntryQuestion(void) {
    UiAddressSetters table = gOv004_AddressEntrySetters;
    int index;

    if (Ov004_IsSetupDialogOpen() != 0) {
        return;
    }
    if (gOv004_AddressEntry->outcome == 0) {
        gOv004_AddressEntry->cursor->attr01 &= ~UI_OAM_MODE_MASK;
        Ov004_SetScreen(Ov004_WaitForAddressEntryFade);
        return;
    }
    Ov004_GetScreenArgs(&index, 0);
    table.fn[index](gOv004_AddressEntry->digits);
    Ov004_SetScreen(Ov004_LeaveAddressEntry);
}
