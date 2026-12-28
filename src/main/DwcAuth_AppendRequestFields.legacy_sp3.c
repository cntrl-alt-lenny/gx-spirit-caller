#include <nitro/os_format.h>
#include "game/dwc_http.h"

extern int func_020aaddc(const char *s); /* the length of a text */
extern int wcslen(const u16 *s);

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
    if (DwcHttp_AppendFormField(http, gDwcAuthSdkVersionKey, text, func_020aaddc(text))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthUserIdKey, fields->userid,
                                func_020aaddc(fields->userid))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthPasswdKey, fields->passwd,
                                func_020aaddc(fields->passwd))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthBssidKey, fields->bssid,
                                func_020aaddc(fields->bssid))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthApInfoKey, fields->apinfo,
                                func_020aaddc(fields->apinfo))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthGameCodeKey, fields->gamecd,
                                func_020aaddc(fields->gamecd))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthMakerCodeKey, fields->makercd,
                                func_020aaddc(fields->makercd))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthUnitCodeKey, fields->unitcd,
                                func_020aaddc(fields->unitcd))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthMacAddressFieldName, fields->macadr,
                                func_020aaddc(fields->macadr))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthLangKey, fields->lang, func_020aaddc(fields->lang))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthBirthKey, fields->birth,
                                func_020aaddc(fields->birth))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthDevTimeKey, fields->devtime,
                                func_020aaddc(fields->devtime))) {
        return 0;
    }
    if (DwcHttp_AppendFormField(http, gDwcAuthDevNameKey, fields->devname,
                                wcslen(fields->devname) * 2)) {
        return 0;
    }
    if (withSsid == 1) {
        if (DwcHttp_AppendFormField(http, gDwcAuthSsidFieldName, fields->ssid,
                                    func_020aaddc(fields->ssid))) {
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
