#include <runtime/string_size.h>

extern void Dwc_FormatDelimitedPair(const char *key, const char *value, char *out, int sep);
extern int Runtime_GetStringLength(const char *s);

int Dwc_AppendDelimitedPair(const char *key, const char *value, char *out, int sep) {
    Dwc_FormatDelimitedPair(key, value, Strchr(out, 0), sep);
    return Runtime_GetStringLength(out);
}
