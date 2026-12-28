/* A double as `requestedDigits` decimal characters, at most 32. `out->power10` is the power of ten
 * of the last one. Infinity and NaN stay as __num2dec_internal leaves them. */
#include "game/base_ten.h"

extern void __num2dec_internal(BaseTen *out, double value);
extern void __rounddec(BaseTen *number, int count);

void __num2dec(const DigitRequest *request, double value, BaseTen *out) {
    int count = request->requestedDigits;
    int i;

    __num2dec_internal(out, value);
    if (out->digitBytes[0] > 9) {
        return;
    }
    if (count > BASE_TEN_DIGITS) {
        count = BASE_TEN_DIGITS;
    }
    __rounddec(out, count);
    while (out->used < count) {
        out->digitBytes[out->used++] = 0;
    }
    out->power10 -= out->used - 1;
    for (i = 0; i < out->used; i++) {
        out->digitBytes[i] += '0';
    }
}
