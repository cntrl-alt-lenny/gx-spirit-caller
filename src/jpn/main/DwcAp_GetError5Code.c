#include "../game/dwc_ap.h"
#include "../game/dwc_session.h"

int DwcAp_GetError5Code(DwcApContext *context) {
    return (context->foundAccessPoint == 0) ? -50099 : -51099;
}
