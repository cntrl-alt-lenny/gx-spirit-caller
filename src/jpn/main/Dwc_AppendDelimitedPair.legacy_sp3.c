#include "../game/dwc_session.h"
#include <runtime/string_size.h>

int Dwc_AppendDelimitedPair(const char *key, const char *value, char *out, int sep) {
    Dwc_FormatDelimitedPair(key, value, Strchr(out, 0), sep);
    return Runtime_GetStringLength(out);
}
