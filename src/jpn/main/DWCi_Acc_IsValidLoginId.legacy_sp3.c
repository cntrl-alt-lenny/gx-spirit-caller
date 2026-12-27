#include <nitro/dwc_friend.h>

int DWCi_Acc_IsValidLoginId(const void *login) {
    return DWCi_Acc_GetFlag_DataType(login) == 1 ? 1 : 0;
}
