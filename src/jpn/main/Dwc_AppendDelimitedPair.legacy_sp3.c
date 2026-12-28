#include <runtime/string_size.h>

extern void Dwc_FormatDelimitedPair(const char *key, const char *value, char *out, int sep);
extern int func_020aace8(const char *s);

int Dwc_AppendDelimitedPair(const char *key, const char *value, char *out, int sep) {
    Dwc_FormatDelimitedPair(key, value, Strchr(out, 0), sep);
    return func_020aace8(out);
}
