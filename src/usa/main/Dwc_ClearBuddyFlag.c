#include "../game/dwc_account.h"
#include "../game/dwc_session.h"

#include <nitro/dwc_friend.h>

void Dwc_ClearBuddyFlag(void *record) {
    if (DWCi_Acc_GetFlag_DataType(record) == DWC_RECORD_PROFILE_ID) {
        DWCi_Acc_SetFlags(record, DWCi_Acc_GetFlags(record) & ~4);
    }
}
