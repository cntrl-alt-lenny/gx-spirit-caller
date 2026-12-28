/* DWC_SetGsProfileId: memset + 2 helpers (sub-sp + pop-pc -> .legacy_sp3.c). */
#include <nitro/dwc_friend.h>
#include <nitro/mi.h>

extern void DWCi_Acc_SetGsProfileId(void *friendData, int profileId);

void DWC_SetGsProfileId(void *self, int profileId) {
    MI_CpuFill8(self, 0, 12);
    DWCi_Acc_SetGsProfileId(self, profileId);
    DWCi_Acc_SetFlag_DataType(self, 3);
}
