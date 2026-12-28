#include <runtime/string.h>
#include <runtime/string_compare.h>
#include <runtime/string_size.h>

extern int Runtime_GetStringLength(const char *s);

int Dwc_ReadDelimitedValue(char *key, char *out, char *text, int sep) {
    char *p;
    char *end;
    int len;
    if (!out) return -1;
    p = Strchr(text, sep);
    if (!p) return -1;
    while (1) {
        if (strncmp((unsigned char *)(p + 1), (unsigned char *)key, Runtime_GetStringLength(key)) == 0) {
            int offset = Runtime_GetStringLength(key);
            offset += (int)p;
            if (sep == ((char *)offset)[1]) break;
        }
        p = Strchr(p + 1, sep);
        if (!p) return -1;
        p = Strchr(p + 1, sep);
        if (!p) return -1;
    }
    p = Strchr(p + 1, sep);
    if (!p) return -1;
    end = Strchr(p + 1, sep);
    if (end) len = end - (p + 1);
    else len = Runtime_GetStringLength(p + 1);
    strncpy(out, p + 1, len);
    out[len] = 0;
    return len;
}





