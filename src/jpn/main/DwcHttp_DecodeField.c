#include "../game/buddy_service.h"
#include "../game/dwc_http.h"

/* Runtime_GetStringLength  the length of a text */

extern int Dwc_DecodeBase64Variant(const char *src, unsigned int len, char *dst, unsigned int size);

/* Decodes a field of the reply into `buf`, with a final zero if there is room for it. Returns what
 * Dwc_DecodeBase64Variant returns, or 0 if there is no such field. */
int DwcHttp_DecodeField(DwcHttp *http, const char *label, char *buf, unsigned int size) {
    char *value = DwcHttp_FindField(http, label);
    int length;

    if (value == 0) {
        return 0;
    }
    length = Dwc_DecodeBase64Variant(value, Runtime_GetStringLength(value), buf, size);
    if (length == -1 || (unsigned int)length >= size) {
        return length;
    }
    buf[length] = 0;
    return length;
}
