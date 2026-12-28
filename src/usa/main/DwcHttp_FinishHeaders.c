#include <nitro/os_format.h>
#include <runtime/string_compare.h>
#include "../game/dwc_http.h"

extern int Runtime_GetStringLength(const char *s); /* the length of a text */

extern char gHttpHeaderEnd[]; /* "\r\n\r\n" */
extern char gDwcHttpConnectionHeader[]; /* "Connection" */
extern char gDwcHttpConnectionCloseValue[]; /* "close" */
extern char gDwcHttpContentLengthFormat[]; /* "%d" */
extern char gDwcHttpContentLengthName[]; /* "Content-Length" */

/* Adds "Connection: close" and, when there is a body, its length. Returns 0, or 1 on failure. */
int DwcHttp_FinishHeaders(DwcHttp *http) {
    char text[8];
    char *request;
    char *found;
    int length;

    if (DwcHttp_InsertHeader(http, gDwcHttpConnectionHeader, gDwcHttpConnectionCloseValue) != 0) {
        return 1;
    }

    request = http->request.buffer;
    found = (char *)strstr((u8 *)request, (u8 *)gHttpHeaderEnd);
    length = Runtime_GetStringLength(found + 4);
    if (length != 0) {
        OS_SNPrintf(text, 7, gDwcHttpContentLengthFormat, length);

        if (DwcHttp_InsertHeader(http, gDwcHttpContentLengthName, text) != 0) {
            return 1;
        }
    }
    return 0;
}
