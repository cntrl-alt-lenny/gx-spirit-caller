/* Runtime_CompareIgnoringCase: minimal pass-through thunk to stricmp. */

#include "../game/runtime_string.h"

int Runtime_CompareIgnoringCase(const char *a, const char *b) {
    return stricmp((const unsigned char *)a, (const unsigned char *)b);
}
