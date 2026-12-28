#include <runtime/string.h>
#include <runtime/string_compare.h>
#include <runtime/string_size.h>

extern int func_020aace8(const char *s);

int Dwc_ReadDelimitedValue(char *key, char *out, char *text, int sep) {
    char *p;
    char *end;
    int len;
    if (!out) return -1;
    p = Strchr(text, sep);
    if (!p) return -1;
    while (1) {
        if (strncmp((unsigned char *)(p + 1), (unsigned char *)key, func_020aace8(key)) == 0) {
            int offset = func_020aace8(key);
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
    else len = func_020aace8(p + 1);
    strncpy(out, p + 1, len);
    out[len] = 0;
    return len;
}





