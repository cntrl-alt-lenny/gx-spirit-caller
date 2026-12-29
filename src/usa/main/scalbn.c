/* scalbn: x times 2 to the power n (C library, ldexp): take x apart, add n to its exponent
 * and put it together again. */

#include "../game/runtime_math.h"

double scalbn(double x, int n) {
    int exponent;
    double fraction = Runtime_SplitDoubleExponent(x, &exponent);

    exponent += n;
    return Runtime_ScaleDoubleByPowerOfTwo(fraction, exponent);
}
