/* DWC_CreateFriendKeyToken: memset + 2 helpers. */
#include <nitro/dwc_friend.h>
#include <nitro/mi.h>

extern void DWCi_Acc_SetFriendKey(void *entry, unsigned long long key);

void DWC_CreateFriendKeyToken(void *self, unsigned long long key) {
    MI_CpuFill8(self, 0, 12);
    DWCi_Acc_SetFriendKey(self, key);
    DWCi_Acc_SetFlag_DataType(self, 2);
}
