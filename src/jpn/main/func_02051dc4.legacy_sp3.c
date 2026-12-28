#include "../game/dwc_match.h"

extern int Dwc_HasError(void);
extern int Dwc_GetSessionState(void);

/* 1 while matching runs and is not being cancelled already. */
int DwcMatch_CanCancelMatch(void) {
    if (Dwc_HasError() != 0) {
        return 0;
    }
    if (DwcMatch_GetWork() == 0 || Dwc_GetSessionState() != DWC_SESSION_MATCHING ||
        DWC_MATCH->isCancelling != 0) {
        return 0;
    }
    return 1;
}
