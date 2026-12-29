#include "../game/dwc_service_data.h"
#include "../game/dwc_status.h"

int Dwc_HasError(void) {
    return gDwcErrorKind != 0;
}
