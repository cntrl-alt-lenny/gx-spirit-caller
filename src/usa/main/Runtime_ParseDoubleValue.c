/* Runtime_ParseDoubleValue: thunk — `Runtime_ParseDouble` with r1 = mov #0x0. */

#include "../game/runtime_math.h"

double Runtime_ParseDoubleValue(const char *str) {
    return Runtime_ParseDouble(str, 0);
}
