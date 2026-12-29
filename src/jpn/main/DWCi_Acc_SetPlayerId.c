#include "../game/dwc_account.h"
#include "game/dwc_record.h"

void DWCi_Acc_SetPlayerId(void *loginId, int playerId) {
    ((DwcRecord *)loginId)->high = playerId;
}
