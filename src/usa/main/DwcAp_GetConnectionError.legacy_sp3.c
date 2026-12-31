#include "../game/dwc_ap.h"
#include "../game/dwc_session.h"

int DwcAp_GetConnectionError(void)
{
    void *p = DwcAp_GetWorkBlock(1);
    int n = DwcAp_GetErrorCode();
    if (n < 4) {
        return DwcAp_GetCodeForErrorKind(n);
    }
    if (n < 5) {
        return DwcAp_GetError4Code();
    }
    if (n == 5) {
        return DwcAp_GetError5Code(p);
    }
    return DwcAp_GetConnectErrorCode(p);
}
