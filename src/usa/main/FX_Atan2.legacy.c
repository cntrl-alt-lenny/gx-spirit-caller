#include "../game/angle_tables.h"

extern int Fx_Divide(int numerator, int denominator);

short FX_Atan2(int x, int y) {
    int numerator, denominator, base, add;

    if (x > 0) {
        if (y > 0) {
            if (y > x) {
                numerator = x;
                denominator = y;
                base = 0;
                add = 1;
            } else if (y < x) {
                numerator = y;
                denominator = x;
                base = 0x1922;
                add = 0;
            } else {
                return 0xc91;
            }
        } else if (y < 0) {
            y = -y;
            if (y < x) {
                numerator = y;
                denominator = x;
                base = 0x1922;
                add = 1;
            } else if (y > x) {
                numerator = x;
                denominator = y;
                base = 0x3244;
                add = 0;
            } else {
                return 0x25b3;
            }
        } else {
            return 0x1922;
        }
    } else if (x < 0) {
        x = -x;
        if (y < 0) {
            y = -y;
            if (y > x) {
                numerator = x;
                denominator = y;
                base = -0x3244;
                add = 1;
            } else if (y < x) {
                numerator = y;
                denominator = x;
                base = -0x1922;
                add = 0;
            } else {
                return -0x25b3;
            }
        } else if (y > 0) {
            if (y < x) {
                numerator = y;
                denominator = x;
                base = -0x1922;
                add = 1;
            } else if (y > x) {
                numerator = x;
                denominator = y;
                base = 0;
                add = 0;
            } else {
                return -0xc91;
            }
        } else {
            return -0x1922;
        }
    } else {
        if (y >= 0) {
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
