#include "../game/dwc_account.h"

int DWCi_Acc_SetFlags(void *record, int flags) {
    return DWCi_Acc_SetMaskBits(record, flags, 0xb, 0x1fffff);
}
