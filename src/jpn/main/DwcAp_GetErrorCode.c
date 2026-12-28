#include "../game/dwc_session.h"

extern DwcApContext *gDwcApContext;

int DwcAp_GetErrorCode(void) {
    return gDwcApContext->error;
}
