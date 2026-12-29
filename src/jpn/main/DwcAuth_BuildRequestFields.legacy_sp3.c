#include "../game/dwc_net_check_data.h"
#include "../game/dwc_auth_text.h"
#include "../game/buddy_service.h"
#include "../game/runtime_string.h"
#include "../game/dwc_http.h"

/* Adds the form fields of a login request: "acctcreate" without a user id, else "login" with the
 * game's code. Returns 0, or a status of the login. */
int DwcAuth_BuildRequestFields(DwcHttp *http, const char *gsbrcd, const u16 *ingamesn) {
    DwcAuthDeviceFields fields;

    if (gDwcAuthWifiInfo.userId == 0) {
        if (DwcHttp_AppendFormField(http, gDwcAuthActionKey, gDwcAuthAcctCreateAction,
                                    Runtime_GetStringLength(gDwcAuthAcctCreateAction))) {
            return 8;
        }
    } else {
        if (DwcHttp_AppendFormField(http, gDwcAuthActionKey, gDwcAuthLoginAction,
                                    Runtime_GetStringLength(gDwcAuthLoginAction))) {
            return 8;
        }
        if (DwcHttp_AppendFormField(http, gDwcAuthGsbrcdKey, gsbrcd, Runtime_GetStringLength(gsbrcd))) {
            return 8;
        }
    }
    if (!DwcAuth_FormatDeviceFields(&fields, &gDwcAuthWifiInfo)) {
        return 5;
    }
    if (!DwcAuth_AppendRequestFields(http, &fields, gDwcNetCheck_IsRedirected)) {
        return 8;
    }
    if (gDwcAuthSendIsWfc == 1) {
        if (DwcHttp_AppendFormField(http, gDwcAuthIsWfcKey, gDwcAuthIsWfcValue,
                                    Runtime_GetStringLength(gDwcAuthIsWfcValue))) {
            return 8;
        }
    }
    if (wcslen(ingamesn) != 0) {
        if (DwcHttp_AppendFormField(http, gDwcAuthIngameNameKey, ingamesn, wcslen(ingamesn) * 2)) {
            return 8;
        }
    }
    return 0;
}
