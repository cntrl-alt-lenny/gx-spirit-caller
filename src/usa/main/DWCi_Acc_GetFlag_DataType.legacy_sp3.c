#include "../game/dwc_account.h"
#include <nitro/dwc_friend.h>

int DWCi_Acc_GetFlag_DataType(const void *friendData) {
    return DWCi_Acc_GetFlags(friendData) & 3;
}
