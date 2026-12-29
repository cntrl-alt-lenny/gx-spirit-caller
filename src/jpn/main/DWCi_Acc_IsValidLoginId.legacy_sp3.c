#include "../game/dwc_account.h"
#include "../game/dwc_session.h"

#include <nitro/dwc_friend.h>

int DWCi_Acc_IsValidLoginId(const DwcRecord *login) {
    return DWCi_Acc_GetFlag_DataType(login) == 1 ? 1 : 0;
}
