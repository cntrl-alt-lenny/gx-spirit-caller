#include <nitro/dwc_friend.h>
#include <nitro/mi.h>

#include "../game/dwc_match.h"

extern int DWCi_Acc_IsAuthentic(const void *userData);
extern void DWCi_Acc_SetGsProfileId(void *friendData, int profileId);

/* The friend record to hand to others: the temporary login id while there is no account yet, else
 * one of type 3 with the server profile id. */
void DWC_CreateExchangeToken(DwcUserData *userData, DwcRecord *token) {
    MI_CpuFill8(token, 0, sizeof(DwcRecord));
    if (DWCi_Acc_IsAuthentic(userData) == 0) {
        *token = userData->tempLoginId;
        return;
    }
    DWCi_Acc_SetGsProfileId(token, userData->profileId);
    DWCi_Acc_SetFlag_DataType(token, 3);
}
