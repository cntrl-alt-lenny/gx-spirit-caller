#include <runtime/string.h>
#include <runtime/string_compare.h>
#include <runtime/string_size.h>

extern int Runtime_GetStringLength(const char *s);

/* Find the named key and copy its value to out. Return the value length or -1 on failure. */
int Dwc_ReadDelimitedValue(char *key, char *out, char *text, int sep) {
    char *separator;
    char *end;
    int length;

    if (!out) {
        return -1;
    }
    separator = Strchr(text, sep);
    if (!separator) {
        return -1;
    }
    while (1) {
        if (strncmp((unsigned char *)(separator + 1), (unsigned char *)key,
                    Runtime_GetStringLength(key)) == 0) {
            /* The original adds the separator address to the length in this order. */
            int keyEnd = Runtime_GetStringLength(key);
            keyEnd += (int)separator;
            if (sep == ((char *)keyEnd)[1]) {
                break;
            }
        }
        separator = Strchr(separator + 1, sep);
        if (!separator) {
            return -1;
        }
        separator = Strchr(separator + 1, sep);
        if (!separator) {
            return -1;
        }
    }
    separator = Strchr(separator + 1, sep);
    if (!separator) {
        return -1;
    }
    end = Strchr(separator + 1, sep);
    if (end) {
        length = end - (separator + 1);
    } else {
        length = Runtime_GetStringLength(separator + 1);
    }
    strncpy(out, separator + 1, length);
    out[length] = 0;
    return length;
}

