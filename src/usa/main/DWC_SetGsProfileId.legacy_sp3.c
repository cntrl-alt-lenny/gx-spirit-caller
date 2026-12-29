/* DWC_SetGsProfileId: memset + 2 helpers (sub-sp + pop-pc -> .legacy_sp3.c). */
#include "../game/dwc_account.h"
#include <nitro/dwc_friend.h>
#include <nitro/mi.h>

void DWC_SetGsProfileId(void *self, int profileId) {
    MI_CpuFill8(self, 0, 12);
    DWCi_Acc_SetGsProfileId(self, profileId);
    DWCi_Acc_SetFlag_DataType(self, 3);
}
