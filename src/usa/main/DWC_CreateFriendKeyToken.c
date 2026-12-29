/* DWC_CreateFriendKeyToken: memset + 2 helpers. */
#include "../game/dwc_account.h"
#include <nitro/dwc_friend.h>
#include <nitro/mi.h>
#include "game/friend.h"

void DWC_CreateFriendKeyToken(DwcRecord *self, unsigned long long key) {
    MI_CpuFill8(self, 0, sizeof(*self));
    DWCi_Acc_SetFriendKey(self, key);
    DWCi_Acc_SetFlag_DataType(self, 2);
}
