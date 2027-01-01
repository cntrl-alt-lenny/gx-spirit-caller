#include "game/runtime_math.h"
#include "game/angle_tables.h"

/* The angle of the point (x, y) in radians with 12 fraction bits: 0x3244 is pi, 0x1922 half of it.
 * The table holds the angles up to an eighth of a turn, so the smaller side is divided by the larger
 * one and the result is added to or taken from the nearest axis. */
short FX_Atan2(int y, int x) {
    int numerator, denominator, base, add;

    if (y > 0) {
        if (x > 0) {
            if (x > y) {
                numerator = y;
                denominator = x;
                base = 0;
                add = 1;
            } else if (x < y) {
                numerator = x;
                denominator = y;
                base = 0x1922;
                add = 0;
            } else {
                return 0xc91;
            }
        } else if (x < 0) {
            x = -x;
            if (x < y) {
                numerator = x;
                denominator = y;
                base = 0x1922;
                add = 1;
            } else if (x > y) {
                numerator = y;
                denominator = x;
                base = 0x3244;
                add = 0;
            } else {
                return 0x25b3;
            }
        } else {
            return 0x1922;
        }
    } else if (y < 0) {
        y = -y;
        if (x < 0) {
            x = -x;
            if (x > y) {
                numerator = y;
                denominator = x;
                base = -0x3244;
                add = 1;
            } else if (x < y) {
                numerator = x;
                denominator = y;
                base = -0x1922;
                add = 0;
            } else {
                return -0x25b3;
            }
        } else if (x > 0) {
            if (x < y) {
                numerator = x;
                denominator = y;
                base = -0x1922;
                add = 1;
            } else if (x > y) {
                numerator = y;
                denominator = x;
                base = 0;
                add = 0;
            } else {
                return -0xc91;
            }
        } else {
            return -0x1922;
        }
    } else {
        if (x >= 0) {
            return 0;
        } else {
            return 0x3244;
        }
    }
    if (denominator == 0) {
        return 0;
    }
    if (add) {
        return (short)(base + gAtanTable[Fx_Divide(numerator, denominator) >> 5]);
    } else {
        return (short)(base - gAtanTable[Fx_Divide(numerator, denominator) >> 5]);
    }
}
