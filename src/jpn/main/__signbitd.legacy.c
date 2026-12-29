/* __signbitd: is x negative? The sign bit of a double (C library). */
#include "../game/runtime_math.h"

int __signbitd(double x) {
    return ((int *)&x)[1] & 0x80000000;
}
