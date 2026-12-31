/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunSoft, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 *
 * Changed to match this game's copy of the function; from s_scalbn.c of fdlibm.
 */
/* Runtime_ScaleDoubleByPowerOfTwo: ldexp from the C library: x times 2 to the power n. Its body is fdlibm's scalbn. */
#include "../game/runtime_math.h"

extern double _dmul(double a, double b);

double Runtime_ScaleDoubleByPowerOfTwo(double x, int n)
{
    int k;
    int hx;
    unsigned int lx;

    if (__fpclassifyd(x) <= 2 || x == 0.0) {
        return x;
    }
    hx = ((int *)&x)[1];
    lx = ((int *)&x)[0];
    k = (hx & 0x7ff00000) >> 20;
    if (k == 0) {
        if ((lx | (hx & 0x7fffffff)) == 0) {
            return x;
        }
        x = _dmul(x, 18014398509481984.0);
        hx = ((int *)&x)[1];
        k = ((hx & 0x7ff00000) >> 20) - 54;
        if (n < -50000) {
            return _dmul(1.0e-300, x);
        }
    }
    if (k == 0x7ff) {
        return x + x;
    }
    k = k + n;
    if (k > 0x7fe) {
        return _dmul(1.0e300, Runtime_CopyDoubleSign(1.0e300, x));
    }
    if (k > 0) {
        ((int *)&x)[1] = (hx & 0x800fffff) | (k << 20);
        return x;
    }
    if (k <= -54) {
        if (n > 50000) {
            return _dmul(1.0e300, Runtime_CopyDoubleSign(1.0e300, x));
        }
        return _dmul(1.0e-300, Runtime_CopyDoubleSign(1.0e-300, x));
    }
    ((int *)&x)[1] = (hx & 0x800fffff) | ((k + 54) << 20);
    return _dmul(5.55111512312578270212e-17, x);
}
