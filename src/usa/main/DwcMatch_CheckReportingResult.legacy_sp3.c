#include "../game/dwc_status.h"
#include "../game/dwc_friends.h"
#include "../game/dwc_login.h"
#include "../game/dwc_search.h"
#include "../game/dwc_session.h"

int DwcMatch_CheckReportingResult(int code) {
    int sub;
    int kind;
    if (code == 0) {
        return 0;
    }
    switch (code) {
    case 1:
        kind = DWC_ERROR_NETWORK;
        sub = -50;
        break;
    case 2:
        kind = DWC_ERROR_NETWORK;
        sub = -60;
        break;
    case 3:
        kind = DWC_ERROR_NETWORK;
        sub = -30;
        break;
    case 4:
        kind = DWC_ERROR_NETWORK;
        sub = -80;
        break;
    case 5:
        kind = DWC_ERROR_NETWORK;
        sub = -20;
        break;
    }
    switch (Dwc_GetSessionState()) {
    case 2:
        DwcLogin_FailLogin(kind, sub - 64000);
        break;
    case 4:
        DwcFriends_FailUpdate(kind, sub - 74000);
        break;
    case 5:
        DwcMatch_Fail(kind, (sub - 84000));
        break;
    default:
        Dwc_SetError(kind, sub - 94000);
        break;
    }
    return code;
}
