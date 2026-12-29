#include "../game/dwc_status.h"

extern int gDwcErrorKind;

int Dwc_HasError(void) {
    return gDwcErrorKind != 0;
}
