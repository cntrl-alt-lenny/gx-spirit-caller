/* The C library's abs. */

#include "game/runtime_math.h"

int Runtime_AbsoluteInt(int x) {
    if (x < 0) {
        return -x;
    }
    return x;
}
