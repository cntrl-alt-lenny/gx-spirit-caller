#include <nitro/dwc_friend.h>

#include "../game/dwc_match.h"

/* What DWC_Auth_GetId fills in about this console. */
typedef struct {
    unsigned long long userId;
    unsigned long long unk8;
    int isValid;
    int unk14;
} ConsoleId;

extern void DWC_Auth_GetId(ConsoleId *id);

/* 0 if the saved account was made on another console. */
int DWC_CheckValidConsole(DwcUserData *userData) {
    ConsoleId id;
    unsigned long long userId;

    if (DWCi_Acc_GetFlag_DataType(&userData->loginId) == 0) {
        return 1;
    }
    DWC_Auth_GetId(&id);
    if (id.isValid == 0) {
        return 0;
    }
    userId = DWCi_Acc_GetUserId(&userData->loginId);
    return id.userId == userId;
}
