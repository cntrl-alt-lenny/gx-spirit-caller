/* DWC_SetGsProfileId: memset + 2 helpers (sub-sp + pop-pc -> .legacy_sp3.c). */
#include <nitro/dwc_friend.h>
#include <nitro/mi.h>

extern void DWCi_Acc_SetGsProfileId(void *self, int a1);
void DWC_SetGsProfileId(void *self, int a1) {
    MI_CpuFill8(self, 0, 12);
    DWCi_Acc_SetGsProfileId(self, a1);
    DWCi_Acc_SetFlag_DataType(self, 3);
}
