/* `magnitude` with the sign of `sign`: the sign is the top bit of a double's second word. */
#include "../game/runtime_math.h"

double Runtime_CopyDoubleSign(double magnitude, double sign)
{
    ((unsigned int *)&magnitude)[1] =
        (((unsigned int *)&magnitude)[1] & 0x7fffffff) | (((unsigned int *)&sign)[1] & 0x80000000);
    return magnitude;
}
