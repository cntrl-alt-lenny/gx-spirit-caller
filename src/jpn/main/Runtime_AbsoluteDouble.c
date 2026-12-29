#include "game/double_bits.h"
#include "../game/runtime_math.h"

double Runtime_AbsoluteDouble(double value) {
    DoubleBits *p = (DoubleBits *)&value;
    p->words.hi &= 0x7fffffff;
    return value;
}
