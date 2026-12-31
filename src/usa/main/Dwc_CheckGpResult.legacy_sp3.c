#include "../game/dwc_friends.h"
#include "../game/dwc_login.h"
#include "../game/dwc_session.h"

int Dwc_CheckGpResult(int code) {
    int detail;
    int kind;

    if (code == 0) {
        return 0;
    }
    switch (code) {
    case 1:
        kind = DWC_ERROR_FATAL;
        detail = -1;
        break;
    case 2:
        kind = DWC_ERROR_FATAL;
        detail = -2;
        break;
    case 3:
        kind = DWC_ERROR_NETWORK;
        detail = -10;
        break;
    case 4:
        kind = DWC_ERROR_NETWORK;
        detail = -20;
        break;
    }
    switch (gDwcControl->state) {
    case DWC_SESSION_CHECKING_SERVER:
        detail += -61000;
        DwcLogin_FailLogin(kind, detail);
        break;
    case DWC_SESSION_LOGGING_IN:
        detail += -61000;
        if (gDwcControl->login.state < DWC_LOGIN_AUTHENTICATING) {
            DwcLogin_FailLogin(kind, detail);
        }
        break;
    case DWC_SESSION_MATCHING:
        detail += -81000;
        DwcMatch_Fail(kind, detail);
        break;
    case DWC_SESSION_UPDATING_FRIENDS:
        detail += -71000;
        break;
    default:
        detail += -91000;
        break;
    }
    DwcFriends_FailUpdate(kind, detail);
    return code;
}
