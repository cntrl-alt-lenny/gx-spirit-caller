#include "../game/dwc_session.h"

extern int gDwcErrorKind;
extern int gDwcErrorCode;

void Dwc_SetError(int error, int detail) {
    if (gDwcErrorKind != DWC_ERROR_FATAL) {
        gDwcErrorKind = error;
        gDwcErrorCode = detail;
    }
}
