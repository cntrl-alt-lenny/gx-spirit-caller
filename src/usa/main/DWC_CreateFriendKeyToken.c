/* DWC_CreateFriendKeyToken: memset + 2 helpers. */
#include <nitro/dwc_friend.h>
#include <nitro/mi.h>

extern void DWCi_Acc_SetFriendKey(void *self, int a1, int a2);
void DWC_CreateFriendKeyToken(void *self, int a1, int a2) {
    MI_CpuFill8(self, 0, 12);
    DWCi_Acc_SetFriendKey(self, a1, a2);
    DWCi_Acc_SetFlag_DataType(self, 2);
}
