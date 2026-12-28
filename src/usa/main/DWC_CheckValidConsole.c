#include <nitro/dwc_friend.h>

#include "../game/dwc_match.h"

#include "../game/console_ids.h"


/* 0 if the saved account was made on another console. */
int DWC_CheckValidConsole(DwcUserData *userData) {
    /* This caller reserves one extra word after the IDs. */
    struct {
        ConsoleIds id;
        int unk14;
    } local;
    unsigned long long userId;

    if (DWCi_Acc_GetFlag_DataType(&userData->loginId) == 0) {
        return 1;
    }
    DWC_Auth_GetId(&local.id);
    if (local.id.isValid == 0) {
        return 0;
    }
    userId = DWCi_Acc_GetUserId(&userData->loginId);
    return local.id.userId == userId;
}
