#include "game/dwc_record.h"

int DWCi_Acc_GetGsProfileId(void *friendData) {
    return ((DwcRecord *)friendData)->low;
}
