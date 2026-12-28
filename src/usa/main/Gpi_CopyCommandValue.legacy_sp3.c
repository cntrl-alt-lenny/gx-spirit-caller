#include "../game/network_text.h"

#include <runtime/string_compare.h>

extern char gGpiKeyNotNullAssert[], gGpiAssertValueNotNull[], gGpiAssertCommandNotNull[], gGpiLengthAssertText[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern int Runtime_GetStringLength(const char *s);

int Gpi_CopyCommandValue(char *line, char *key, char *out, int size) {
    int delimiter;
    char *start;
    int i;
    int c;
    if (line == 0) Assert_Fail(gGpiAssertCommandNotNull, gGpiUtilityFileName, 0, 0x10d);
    if (key == 0) Assert_Fail(gGpiKeyNotNullAssert, gGpiUtilityFileName, 0, 0x10e);
    if (out == 0) Assert_Fail(gGpiAssertValueNotNull, gGpiUtilityFileName, 0, 0x10f);
    if (size <= 0) Assert_Fail(gGpiLengthAssertText, gGpiUtilityFileName, 0, 0x110);
    delimiter = *key;
    start = (char *)strstr((unsigned char *)line, (const unsigned char *)key);
    if (start == 0) return 0;
    start += Runtime_GetStringLength(key);
    size--;
    i = 0;
    while (i < size && (c = start[i]) != 0 && c != delimiter) {
        out[i] = c;
        i++;
    }
    out[i] = 0;
    return 1;
}



