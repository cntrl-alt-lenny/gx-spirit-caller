/* Runtime_Power: pow. */

#include "../game/runtime_math.h"

double Runtime_Power(double x, double y) {
    return __ieee754_pow(x, y);
}
