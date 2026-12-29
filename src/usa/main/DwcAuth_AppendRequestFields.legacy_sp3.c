#include "../game/buddy_service.h"
#include "../game/runtime_string.h"
#include <nitro/os_format.h>
#include "../game/dwc_http.h"

/* Runtime_GetStringLength  the length of a text */

extern char gDwcAuthSdkVersionFormat[]; /* "%03d%03d" */
extern char gDwcAuthSdkVersionKey[]; /* "sdkver" */
extern char gDwcAuthUserIdKey[]; /* "userid" */
extern char gDwcAuthPasswdKey[]; /* "passwd" */
extern char gDwcAuthBssidKey[]; /* "bssid" */
extern char gDwcAuthApInfoKey[]; /* "apinfo" */
extern char gDwcAuthGameCodeKey[]; /* "gamecd" */
extern char gDwcAuthMakerCodeKey[]; /* "makercd" */
extern char gDwcAuthUnitCodeKey[]; /* "unitcd" */
extern char gDwcAuthMacAddressFieldName[]; /* "macadr" */
extern char gDwcAuthLangKey[]; /* "lang" */
extern char gDwcAuthBirthKey[]; /* "birth" */
extern char gDwcAuthDevTimeKey[]; /* "devtime" */
extern char gDwcAuthDevNameKey[]; /* "devname" */
extern char gDwcAuthSsidFieldName[]; /* "ssid" */
extern char gDwcAuthUserAgentFormat[]; /* "Nitro WiFi SDK/%d.%d" */
extern char gDwcAuthUserAgentHeader[]; /* "User-Agent" */
extern char gDwcAuthGameCodeHeader[]; /* "HTTP_X_GAMECD" */

/* Adds the device's form fields and two headers to the request. Returns 1, or 0 on failure. */
int DwcAuth_AppendRequestFields(DwcHttp *http, const DwcAuthDeviceFields *fields, int withSsid) {
    char text[0x21];

    OS_SNPrintf(text, sizeof(text), gDwcAuthSdkVersionFormat, 1, 2);
    if (DwcHttp_AppendFormField(http, gDwcAuthSdkVersionKey, text, Runtime_GetStringLength(text))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthUserIdKey, fields->userid,
                                Runtime_GetStringLength(fields->userid))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthPasswdKey, fields->passwd,
                                Runtime_GetStringLength(fields->passwd))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthBssidKey, fields->bssid,
                                Runtime_GetStringLength(fields->bssid))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthApInfoKey, fields->apinfo,
                                Runtime_GetStringLength(fields->apinfo))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthGameCodeKey, fields->gamecd,
                                Runtime_GetStringLength(fields->gamecd))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthMakerCodeKey, fields->makercd,
                                Runtime_GetStringLength(fields->makercd))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthUnitCodeKey, fields->unitcd,
                                Runtime_GetStringLength(fields->unitcd))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthMacAddressFieldName, fields->macadr,
                                Runtime_GetStringLength(fields->macadr))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthLangKey, fields->lang, Runtime_GetStringLength(fields->lang))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthBirthKey, fields->birth,
                                Runtime_GetStringLength(fields->birth))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthDevTimeKey, fields->devtime,
                                Runtime_GetStringLength(fields->devtime))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthDevNameKey, fields->devname,
                                wcslen(fields->devname) * 2)) {
        return 0;
    }
    if (withSsid == 1) {
        if (DwcHttp_AppendFormField(http, gDwcAuthSsidFieldName, fields->ssid,
                                    Runtime_GetStringLength(fields->ssid))) {
            return 0;
        }
    }
    OS_SNPrintf(text, sizeof(text), gDwcAuthUserAgentFormat, 1, 2);
    if (DwcHttp_InsertHeader(http, gDwcAuthUserAgentHeader, text)) {
        return 0;
    }
    if (DwcHttp_InsertHeader(http, gDwcAuthGameCodeHeader, fields->gamecd)) {
        return 0;
    }
    return 1;
}
