#include "game/fixed_math.h"
#include "game/runtime_math.h"

typedef unsigned short u16;

/* The angle of the point (x, y); 0x10000 is a full turn. Works like FX_Atan2, but the larger side
 * ends up in `x`. */
u16 FX_Atan2Idx(int y, int x) {
    int base, add, numerator;

    if (y > 0) {
        if (x > 0) {
            if (x > y) {
                numerator = y;
                base = 0;
                add = 1;
            } else if (x < y) {
                numerator = x;
                x = y;
                base = 0x4000;
                add = 0;
            } else {
                return 0x2000;
            }
        } else if (x < 0) {
            x = -x;
            if (x < y) {
                numerator = x;
                x = y;
                base = 0x4000;
                add = 1;
            } else if (x > y) {
                numerator = y;
                base = 0x8000;
                add = 0;
            } else {
                return 0x6000;
            }
        } else {
            return 0x4000;
        }
    } else if (y < 0) {
        y = -y;
        if (x < 0) {
            x = -x;
            if (x > y) {
                base = -0x8000;
                numerator = y;
                add = 1;
            } else if (x < y) {
                numerator = x;
                x = y;
                base = -0x4000;
                add = 0;
            } else {
                return 0xa000;
            }
        } else if (x > 0) {
            if (x < y) {
                numerator = x;
                x = y;
                base = -0x4000;
                add = 1;
            } else if (x > y) {
                base = 0;
                numerator = y;
                add = 0;
            } else {
                return 0xe000;
            }
        } else {
            return 0xc000;
        }
    } else {
        if (x >= 0) {
            return 0;
        }
        return 0x8000;
    }
    if (x == 0) {
        return 0;
    }
    if (add) {
        return base + gAtanIndexTable[Fx_Divide(numerator, x) >> 5];
    }
    return base - gAtanIndexTable[Fx_Divide(numerator, x) >> 5];
}
