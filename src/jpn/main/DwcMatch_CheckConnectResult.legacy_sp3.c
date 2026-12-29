#include "../game/dwc_status.h"
#include "../game/dwc_peers.h"
#include "../game/dwc_session.h"

int DwcMatch_CheckConnectResult(int code) {
    int kind;
    int sub;
    if (code == 0) {
        return 0;
    }
    switch (code) {
    case 1:
        kind = 9;
        sub = -1;
        break;
    case 2:
    case 5:
        kind = 0;
        sub = 0;
        code = 0;
        break;
    case 3:
        kind = DWC_ERROR_NETWORK;
        sub = -10;
        break;
    case 4:
        kind = DWC_ERROR_NETWORK;
        sub = -30;
        break;
    case 6:
        kind = DWC_ERROR_NETWORK;
        sub = -70;
        break;
    case 7:
        kind = DWC_ERROR_NETWORK;
        sub = -80;
        break;
    }
    if (kind != 0) {
        DwcMatch_Fail(kind, (sub - 87000));
    }
    return code;
}
