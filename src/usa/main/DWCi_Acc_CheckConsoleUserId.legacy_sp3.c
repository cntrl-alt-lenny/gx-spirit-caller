#include "../game/dwc_account.h"
#include "../game/dwc_session.h"

#include <nitro/dwc_friend.h>

#include "../game/console_ids.h"


int DWCi_Acc_CheckConsoleUserId(DwcRecord *p) {
    ConsoleIds ids;

    DWC_Auth_GetId(&ids);
    if (ids.isValid) {
        return ids.userId == DWCi_Acc_GetUserId(p);
    } else {
        return ids.newUserId == DWCi_Acc_GetUserId(p);
    }
}
