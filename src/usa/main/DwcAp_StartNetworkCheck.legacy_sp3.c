#include "../game/dwc_ap_work.h"
#include "../game/dwc_http.h"

int DwcAp_StartNetworkCheck(void) {
    if (DwcNetCheck_StartCheck(DwcAp_GetWorkBlock(8)) == 0) {
        return 0xe;
    }
    DwcAp_RecordError(3);
    return 0x11;
}
