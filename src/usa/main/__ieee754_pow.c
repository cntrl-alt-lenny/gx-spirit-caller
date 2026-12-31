#include "../game/runtime_data.h"
#include "../game/runtime_math.h"
#include "../game/pow_tables.h"
#include "../game/float_constants.h"

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 *
 * Changed to match this game's copy of the function; from e_pow.c of fdlibm.
 */
typedef unsigned int u32;
#define HI(x) (((int *)&(x))[1])
#define LO(x) (((u32 *)&(x))[0])
extern double _dadd(double, double);
extern double _dsub(double, double);
extern double _dmul(double, double);
extern double _ddiv(double, double);
extern double _dsqrt(double);
extern double _f2d(float);
#define A(a, b) _dadd((a), (b))
#define S(a, b) _dsub((a), (b))
#define M(a, b) _dmul((a), (b))
#define D(a, b) _ddiv((a), (b))
double __ieee754_pow(double x, double y) {
    double z, ax, z_h, z_l, p_h, p_l;
    double y1, t1, r, t, u, v, w;
    double ss, s2, s_h, s_l, t_h, t_l;
    int i, j, k, yisint, n, m;
    int hx, hy, ix, iy;
    u32 lx, ly;
    double t2, s;

    hx = HI(x);
    lx = LO(x);
    hy = HI(y);
    ly = LO(y);
    ix = hx & 0x7fffffff;
    iy = hy & 0x7fffffff;
    if ((iy | ly) == 0) {
        return 1.0;
    }
    if (ix > 0x7ff00000 || (ix == 0x7ff00000 && lx != 0) || iy > 0x7ff00000 ||
        (iy == 0x7ff00000 && ly != 0)) {
        return A(x, y);
    }
    yisint = 0;
    if (hx < 0) {
        if (iy >= 0x43400000) {
            yisint = 2;
        } else if (iy >= 0x3ff00000) {
            k = (iy >> 20) - 0x3ff;
            if (k > 20) {
                j = ly >> (52 - k);
                if ((u32)(j << (52 - k)) == ly) {
                    yisint = 2 - (j & 1);
                }
            } else if (ly == 0) {
                j = iy >> (20 - k);
                if ((j << (20 - k)) == iy) {
                    yisint = 2 - (j & 1);
                }
            }
        }
    }
    if (ly == 0) {
        if (iy == 0x7ff00000) {
            if (((ix - 0x3ff00000) | lx) == 0) {
                return S(y, y);
            } else if (ix >= 0x3ff00000) {
                return hy >= 0 ? y : 0.0;
            } else {
                return hy < 0 ? S(0.0, y) : 0.0;
            }
        }
        if (iy == 0x3ff00000) {
            if (hy < 0) {
                return D(1.0, x);
            } else {
                return x;
            }
        }
        if (hy == 0x40000000) {
            return M(x, x);
        }
        if (hy == 0x3fe00000) {
            if (hx >= 0) {
                return _dsqrt(x);
            }
        }
    }
    ax = Runtime_AbsoluteDouble(x);
    if (lx == 0) {
        if (ix == 0x7ff00000 || ix == 0 || ix == 0x3ff00000) {
            z = ax;
            if (hy < 0) {
                z = D(1.0, z);
            }
            if (hx < 0) {
                if (((ix - 0x3ff00000) | yisint) == 0) {
                    z = D(S(z, z), S(z, z));
                } else if (yisint == 1) {
                    z = S(0.0, z);
                }
            }
            return z;
        }
    }
    if ((((hx >> 31) + 1) | yisint) == 0) {
        gErrno = 33;
        return _f2d(gFloatNanBits.value);
    }

    if (iy > 0x41e00000) {
        if (iy > 0x43f00000) {
            if (ix <= 0x3fefffff) {
                return hy < 0 ? (1.0 / 0.0) : 0.0;
            }
            if (ix >= 0x3ff00000) {
                return hy > 0 ? (1.0 / 0.0) : 0.0;
            }
        }
        if (ix < 0x3fefffff) {
            return hy < 0 ? (1.0 / 0.0) : 0.0;
        }
        if (ix > 0x3ff00000) {
            return hy > 0 ? (1.0 / 0.0) : 0.0;
        }
        t = S(x, 1.0);
        w = M(M(t, t), S(0.5, M(t, S(0.33333333333333333, M(0.25, t)))));
        u = M(1.44269502162933349609, t);
        v = S(M(1.92596299112661746887e-8, t), M(1.44269504088896338700, w));
        t1 = A(u, v);
        LO(t1) = 0;
        t2 = S(v, S(t1, u));
    } else {

        n = 0;
        if (ix < 0x00100000) {
            ax = M(ax, 9007199254740992.0);
            n -= 53;
            ix = HI(ax);
        }
        n += (ix >> 20) - 0x3ff;
        j = ix & 0x000fffff;
        ix = j | 0x3ff00000;
        if (j <= 0x3988e) {
            k = 0;
        } else if (j < 0xbb67a) {
            k = 1;
        } else {
            k = 0;
            n += 1;
            ix -= 0x00100000;
        }
        HI(ax) = ix;
        u = S(ax, gPowBreakpoints[k]);
        v = D(1.0, A(ax, gPowBreakpoints[k]));
        ss = M(u, v);
        s_h = ss;
        LO(s_h) = 0;
        t_h = 0.0;
        HI(t_h) = ((ix >> 1) | 0x20000000) + 0x00080000 + (k << 18);
        t_l = S(ax, S(t_h, gPowBreakpoints[k]));
        s_l = M(v, S(S(u, M(s_h, t_h)), M(s_h, t_l)));
        s2 = M(ss, ss);
        r = M(M(s2, s2),
              A(0.599999999999994648725,
                M(s2,
                  A(0.428571428578550183776,
                    M(s2, A(0.333333329818377434552,
                            M(s2, A(0.272728123808534, M(s2, A(0.23066074577556175,
                                                               M(0.20697501780033842, s2)))))))))));
        r = A(r, M(s_l, A(s_h, ss)));
        s2 = M(s_h, s_h);
        t_h = A(A(3.0, s2), r);
        LO(t_h) = 0;
        t_l = S(r, S(S(t_h, 3.0), s2));
        u = M(s_h, t_h);
        v = A(M(s_l, t_h), M(t_l, ss));
        p_h = A(u, v);
        LO(p_h) = 0;
        p_l = S(v, S(p_h, u));
        z_h = M(0.961796700954437255859, p_h);
        z_l = A(gPowLog2BaseLow[k],
                A(M(-7.02846165095275826516e-9, p_h), M(0.96179669392597558481, p_l)));
        t = _dflt(n);
        t1 = A(t, A(A(z_h, z_l), gPowLog2High[k]));
        LO(t1) = 0;
        t2 = S(z_l, S(S(S(t1, t), gPowLog2High[k]), z_h));
    }

    s = 1.0;
    if ((((hx >> 31) + 1) | (yisint - 1)) == 0) {
        s = -1.0;
    }
    y1 = y;
    LO(y1) = 0;
    p_l = A(M(t1, S(y, y1)), M(y, t2));
    p_h = M(y1, t1);
    z = A(p_l, p_h);
    j = HI(z);
    i = LO(z);
    if (j >= 0x40900000) {
        if (((j - 0x40900000) | i) != 0) {
            return M(1.0e300, M(1.0e300, s));
        }
        if ((8.0085662595372944372e-17 + p_l) > (z - p_h)) {
            return M(1.0e300, M(1.0e300, s));
        }
    } else if ((j & 0x7fffffff) >= 0x4090cc00) {
        if (((j + 0x3f6f3400) | i) != 0) {
            return M(1.0e-300, M(1.0e-300, s));
        }
        if (p_l <= S(z, p_h)) {
            return M(1.0e-300, M(1.0e-300, s));
        }
    }
    i = j & 0x7fffffff;
    k = (i >> 20) - 0x3ff;
    m = 0;
    if (i > 0x3fe00000) {
        n = j + (0x00100000 >> (k + 1));
        k = ((n & 0x7fffffff) >> 20) - 0x3ff;
        t = 0.0;
        HI(t) = n & ~(0x000fffff >> k);
        m = ((n & 0x000fffff) | 0x00100000) >> (20 - k);
        if (j < 0) {
            m = -m;
        }
        p_h = S(p_h, t);
    }
    t = A(p_l, p_h);
    LO(t) = 0;
    u = M(0.693147182464599609375, t);
    v = A(M(0.693147180559945309417, S(p_l, S(t, p_h))), M(-1.90465429995776804525e-9, t));
    z = A(u, v);
    w = S(v, S(z, u));
    t = M(z, z);
    t1 = S(z, M(t, A(0.166666666666666019037,
                     M(t, A(-0.00277777777770155933842,
                            M(t, A(0.0000661375632143793436117,
                                   M(t, A(-0.00000165339022054652515390,
                                          M(0.0000000413813679705723846024, t))))))))));
    r = S(D(M(z, t1), S(t1, 2.0)), A(w, M(z, w)));
    z = S(1.0, S(r, z));
    j = HI(z);
    j += m << 20;
    if ((j >> 20) <= 0) {
        z = scalbn(z, m);
    } else {
        HI(z) += m << 20;
    }
    return M(s, z);
}
