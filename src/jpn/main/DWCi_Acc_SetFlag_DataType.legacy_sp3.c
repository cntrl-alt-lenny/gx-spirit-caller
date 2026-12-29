#include "../game/dwc_account.h"

void DWCi_Acc_SetFlag_DataType(void *self, int flags) {
    int v = DWCi_Acc_GetFlags(self);
    DWCi_Acc_SetFlags(self, (v & ~3) | flags);
}
