#include "../game/dwc_service_data.h"
#include "../game/dwc_session.h"

void Dwc_SetError(int error, int detail) {
    if (gDwcErrorKind != DWC_ERROR_FATAL) {
        gDwcErrorKind = error;
        gDwcErrorCode = detail;
    }
}
