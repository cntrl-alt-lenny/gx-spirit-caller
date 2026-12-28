/* A number from the digit characters of `text`, at most 32; `power10` is the power of ten of the
 * first. Further characters are meant to round it, but the first of them is compared with the
 * number 5, not the character, so any digit there rounds up. */
#include "game/base_ten.h"

extern void __dorounddecup(BaseTen *number, int count);

void __str2dec(BaseTen *out, const char *text, int power10) {
    int i = 0;

    out->power10 = (short)power10;
    out->negative = 0;
    while (i < BASE_TEN_DIGITS && *text != 0) {
        char c = *text++;

        out->digitBytes[i] = (unsigned char)(c - '0');
        i++;
    }
    out->used = (unsigned char)i;
    if (*text == 0) {
        return;
    }
    if (*text < 5) {
        return;
    }
    if (*text <= 5) {
        char next = text[1];

        text++;
        if (next == 0) {
            goto tie;
        }
        for (;;) {
            if (next != '0') {
                goto roundUp;
            }
            next = *++text;
            if (next == 0) {
                goto tie;
            }
        }
    tie: {
        unsigned char last = out->digitBytes[i - 1];

        if ((last & 1) == 0) {
            return;
        }
    }
    }
roundUp:
    __dorounddecup(out, out->used);
}
