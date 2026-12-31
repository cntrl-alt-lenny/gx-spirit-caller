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
 * Changed to match this game's copy of the function; from s_frexp.c of fdlibm.
 */
#include "../game/runtime_math.h"

extern double _dmul(double, double);
double Runtime_SplitDoubleExponent(double x, int *eptr)
{
    int hx, ix, lx;
    hx = ((int *)&x)[1];
    ix = hx & 0x7fffffff;
    lx = ((int *)&x)[0];
    *eptr = 0;
    if (ix >= 0x7ff00000 || ((ix | lx) == 0)) {
        return x;
    }
    if (ix < 0x100000) {
        x = _dmul(x, 18014398509481984.0);
        *eptr = -54;
        hx = ((int *)&x)[1];
    ix = hx & 0x7fffffff;
    }
    *eptr += (ix >> 20) - 1022;
    ((int *)&x)[1] = (hx & 0x800fffff) | 0x3fe00000;
    return x;
}
