/* The certificate check's callback of a DwcHttp request (DwcHttpSsl.filterErrors): takes bit 15 out
 * of the error flags. The other two arguments are not used. */
#include "../game/dwc_http.h"

unsigned int DwcHttp_ClearErrorBit15(unsigned int errors, void *context, int certIndex) {
    if (errors & 0x8000) {
        errors &= ~0x8000;
    }
    return errors;
}
