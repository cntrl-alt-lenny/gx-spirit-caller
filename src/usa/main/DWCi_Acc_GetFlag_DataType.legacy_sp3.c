#include <nitro/dwc_friend.h>

extern unsigned int DWCi_Acc_GetFlags(const void *record);

int DWCi_Acc_GetFlag_DataType(const void *friendData) {
    return DWCi_Acc_GetFlags(friendData) & 3;
}
