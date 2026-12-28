#include <runtime/stdio.h>
#include "../game/dwc_http.h"

extern int gDwcAuthResult, gErrno;
extern char gDwcAuthDateHeader[], gDwcAuthHttpResultKey[], gDwcAuthReturnCodeKey[], gDwcAuthTokenKey[];
extern char gDwcAuthLocatorKey[], gDwcAuthChallengeFieldName[], gDwcAuth_DateTimeKey[], gDwcAuthCookieHeader[];
extern int DwcAuth_SetServerTimeOffset(const char *s);
extern int strtol(const char *str, char **endptr, int base);
extern int Runtime_GetStringLength(const char *s);

/* Takes the login's result out of the reply's fields. Returns 0 when it could read the return code,
 * whatever that says. Else 12, 14 or 18, which DwcAuth_ProcessReply does not tell apart. */
int DwcAuth_ParseReply(void) {
    char *end = 0;
    int status;
    int value;

    end = DwcHttp_FindField(gDwcAuthWork->http, gDwcAuthDateHeader);
    if (end != 0) {
        DwcAuth_SetServerTimeOffset(end);
    }
    end = 0;
    gErrno = 0;
    status = atol(DwcHttp_FindField(gDwcAuthWork->http, gDwcAuthHttpResultKey));
    if (gErrno == 0x22) {
        gDwcAuthWork->result.code = DWC_AUTH_CODE_ERROR + 1;
        return 12;
    }
    if (status != 200) {
        gDwcAuthWork->result.code = 23000 + status;
        return 18;
    }
    if (DwcHttp_DecodeField(gDwcAuthWork->http, gDwcAuthReturnCodeKey, gDwcAuthWork->result.returncd,
                            sizeof(gDwcAuthWork->result.returncd)) <= 0) {
        gDwcAuthWork->result.code = DWC_AUTH_CODE_ERROR + 1;
        return 14;
    }
    value = strtol(gDwcAuthWork->result.returncd, &end, 10);
    if (end != gDwcAuthWork->result.returncd + Runtime_GetStringLength(gDwcAuthWork->result.returncd)) {
        gDwcAuthWork->result.code = DWC_AUTH_CODE_ERROR + 1;
        return 12;
    }
    gDwcAuthWork->result.code = 20000 + value;
    if (value < 100) {
        gDwcAuthWork->result.token[0] = 0;
        gDwcAuthWork->result.locator[0] = 0;
        gDwcAuthWork->result.challenge[0] = 0;
        gDwcAuthWork->result.datetime[0] = 0;
        gDwcAuthWork->result.cookie[0] = 0;
        DwcHttp_DecodeField(gDwcAuthWork->http, gDwcAuthTokenKey, gDwcAuthWork->result.token,
                            sizeof(gDwcAuthWork->result.token));
        DwcHttp_DecodeField(gDwcAuthWork->http, gDwcAuthLocatorKey, gDwcAuthWork->result.locator,
                            sizeof(gDwcAuthWork->result.locator));
        DwcHttp_DecodeField(gDwcAuthWork->http, gDwcAuthChallengeFieldName, gDwcAuthWork->result.challenge,
                            sizeof(gDwcAuthWork->result.challenge));
        DwcHttp_DecodeField(gDwcAuthWork->http, gDwcAuth_DateTimeKey, gDwcAuthWork->result.datetime,
                            sizeof(gDwcAuthWork->result.datetime));
        DwcHttp_CopyField(gDwcAuthWork->http, gDwcAuthCookieHeader, gDwcAuthWork->result.cookie,
                          sizeof(gDwcAuthWork->result.cookie));
        gDwcAuthWork->result.cookie[0x2b] = 0;
        if (value != 40) {
            gDwcAuthResult = 1;
        } else {
            gDwcAuthResult = 2;
        }
    }
    return 0;
}
