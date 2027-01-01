#include "game/dwc_service_data.h"
#include "game/dwc_session.h"
#include "game/dwc_status.h"

/* Forgets the last error, unless it is a fatal one. */
void Dwc_ClearError(void) {
    if (gDwcErrorKind != DWC_ERROR_FATAL) {
        gDwcErrorKind = 0;
        gDwcErrorCode = 0;
    }
}
