#include <nitro/mi.h>
#include <runtime/string_compare.h>
#include "../game/dwc_http.h"

extern char gHttpHeaderEnd[]; /* "\r\n\r\n" */
extern char gHttpStatusSeparator[]; /* " " */
extern char gDwcHttpResultKey[]; /* "httpresult" */
extern char gHttpStatusOkText[]; /* "200" */
extern char gHttpLineEnd[]; /* "\r\n" */
extern char gHttpHeaderSeparator[]; /* ": " */
extern char gHttpKeyValueSeparator[]; /* "=" */
extern char gHttpFormFieldSeparator[]; /* "&" */
extern int Runtime_GetStringLength(const char *s); /* the length of a text */

/* strstr for plain text. */
#define FIND(s, n) ((char *)strstr((u8 *)(s), (const u8 *)(n)))

/* Fills http->entry from the reply: the status as "httpresult" and, unless statusOnly is 1 or the
 * status is not 200, the header lines and each "label=value" of the body. Only header lines written
 * "label: value" are read reliably. Returns 0 on failure. It puts the reply's text back as it
 * was. */
int DwcHttp_ParseResponse(DwcHttp *http, int statusOnly) {
    DwcHttpResult result;
    int savedSeparator;
    char *separator;
    char *headerEnd, *bodyEnd, *cursor, *value, *colon, *valueEnd, *text, *status;
    int savedStatus, savedValueEnd;

    result.entry = http->entry;
    result.capacity = DWC_HTTP_FIELD_COUNT;
    result.count = 0;
    MI_CpuFill8(result.entry, 0, sizeof(http->entry));
    text = http->reply.buffer;
    headerEnd = FIND(text, gHttpHeaderEnd);
    if (headerEnd == 0) {
        return 0;
    }
    bodyEnd = headerEnd + 4 + Runtime_GetStringLength(headerEnd + 4);
    /* value is the first space here, not a field's value; the status is the three digits after
     * it. */
    value = FIND(text, gHttpStatusSeparator);
    if (value == 0) {
        return 0;
    }
    status = value + 1;
    savedStatus = status[3];
    status[3] = 0;
    if (DwcHttp_AddResponseField(http, &result, gDwcHttpResultKey, status) != 1) {
        status[3] = savedStatus;
        return 0;
    }
    status[3] = savedStatus;
    if (statusOnly == 1 || strncmp((u8 *)status, (u8 *)gHttpStatusOkText, 3) != 0) {
        return 1;
    }
    cursor = FIND(status + 4, gHttpLineEnd);
    if (cursor == 0) {
        return 0;
    }
    cursor += 2;
    while (cursor[0] != '\r' && cursor[1] != '\n') {
        colon = FIND(cursor, gHttpHeaderSeparator);
        if (colon == 0) {
            break;
        }
        savedSeparator = *colon;
        value = colon + 2;
        *colon = 0;
        valueEnd = FIND(value, gHttpLineEnd);
        if (valueEnd == 0) {
            *colon = savedSeparator;
            break;
        }
        savedValueEnd = *valueEnd;
        *valueEnd = 0;
        if (DwcHttp_AddResponseField(http, &result, cursor, value) != 1) {
            *colon = savedSeparator;
            *valueEnd = savedValueEnd;
            return 0;
        }
        cursor = value + Runtime_GetStringLength(value) + 2;
        *colon = savedSeparator;
        *valueEnd = savedValueEnd;
    }
    cursor = headerEnd + 4;
    while (cursor < bodyEnd) {
        separator = FIND(cursor, gHttpKeyValueSeparator);
        if (separator == 0) {
            break;
        }
        savedSeparator = *separator;
        value = separator + 1;
        *separator = 0;
        valueEnd = FIND(value, gHttpFormFieldSeparator);
        if (valueEnd == 0) {
            valueEnd = FIND(value, gHttpLineEnd);
        }
        if (valueEnd != 0) {
            savedValueEnd = *valueEnd;
            *valueEnd = 0;
        }
        if (DwcHttp_AddResponseField(http, &result, cursor, value) != 1) {
            *separator = savedSeparator;
            if (valueEnd != 0) {
                *valueEnd = savedValueEnd;
            }
            return 0;
        }
        cursor = value + Runtime_GetStringLength(value) + 1;
        *separator = savedSeparator;
        if (valueEnd != 0) {
            *valueEnd = savedValueEnd;
        }
    }
    return 1;
}
