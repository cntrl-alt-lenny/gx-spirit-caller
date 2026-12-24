#include "ov004_wifi.h"

typedef void (*Handler)(void *arg);

typedef struct {
    Handler fn[5];
} HandlerTable;

extern HandlerTable gOv004_AddressEntrySetters;

void Ov004_FinishAddressEntryQuestion(void) {
    HandlerTable table = gOv004_AddressEntrySetters;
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
