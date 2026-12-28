/* Dwc_FormatDelimitedPair: write one key and its value to out, each preceded by the
 * separator character. */
#include <nitro/os_format.h>

extern char gDwcDelimitedPairFormat[];
extern int Runtime_GetStringLength(const char *s);

void Dwc_FormatDelimitedPair(const char *key, const char *value, char *out, int sep) {
    OS_SNPrintf(out, 0x1000, gDwcDelimitedPairFormat, sep, key, sep, value);
    Runtime_GetStringLength(out);
}
