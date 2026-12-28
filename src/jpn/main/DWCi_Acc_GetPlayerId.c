#include "game/dwc_record.h"

int DWCi_Acc_GetPlayerId(void *loginId) {
    return ((DwcRecord *)loginId)->high;
}
