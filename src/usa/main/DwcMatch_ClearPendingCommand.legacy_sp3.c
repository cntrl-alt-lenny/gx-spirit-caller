#include "../game/dwc_match.h"

/* Forgets the command that may have to be sent again. */
void DwcMatch_ClearPendingCommand(void) {
    DWC_MATCH->resend.command = DWC_CMD_NONE;
    DWC_MATCH->resend.retries = 0;
}
