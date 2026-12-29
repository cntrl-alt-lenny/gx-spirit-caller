#include "../game/dwc_peers.h"
#include "../game/dwc_session.h"

/* Only results 1 to 4 set both error arguments. */
int DwcMatch_CheckGpResult(int result) {
    int kind, detail;

    if (result == 0) {
        return 0;
    }

    switch (result) {
    case 1:
        kind = DWC_ERROR_FATAL;
        detail = ~0;
        break;
    case 2:
        kind = DWC_ERROR_FATAL;
        detail = ~1;
        break;
    case 3:
        kind = DWC_ERROR_NETWORK;
        detail = ~9;
        break;
    case 4:
        kind = DWC_ERROR_NETWORK;
        detail = ~0x13;
        break;
    }

    DwcMatch_Fail(kind, detail + 0xfffec398);
    return result;
}
