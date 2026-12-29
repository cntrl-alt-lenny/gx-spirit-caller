#include "../game/dwc_account.h"
#include "game/dwc_record.h"

void DWCi_Acc_SetGsProfileId(void *friendData, int profileId) {
    ((DwcRecord *)friendData)->low = profileId;
}
