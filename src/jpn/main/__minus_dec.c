/* difference = larger - smaller, where `larger` must not be the smaller one.
 * Digits of `smaller` beyond the 32nd place only decide the rounding. */
#include "../game/base_ten.h"

void __minus_dec(BaseTen *difference, const BaseTen *larger, const BaseTen *smaller) {
    int count;
    const unsigned char *subtrahend;
    unsigned char *store;
    unsigned char *first;
    unsigned char *to;
    const unsigned char *from;
    const unsigned char *cut;
    unsigned char *lender;
    int shift;
    int borrow;
    int used;
    unsigned char *end;
    unsigned char dropped;
    unsigned char *lead;
    unsigned char *start;
    unsigned char *last;

    *difference = *larger;
    if (smaller->digitBytes[0] == 0) {
        return;
    }
    /* Pad the result with zeros down to the last place that either number has. */
    count = difference->used;
    if (count < smaller->used) {
        count = smaller->used;
    }
    shift = difference->power10 - smaller->power10;
    count += shift;
    if (count > BASE_TEN_DIGITS) {
        count = BASE_TEN_DIGITS;
    }
    while (difference->used < count) {
        difference->digitBytes[difference->used++] = 0;
    }
    /* Subtract from the right. `smaller` starts `shift` places further right. */
    first = difference->digitBytes;
    to = first + count;
    if (smaller->used + shift < count) {
        to = first + (smaller->used + shift);
    }
    subtrahend = smaller->digitBytes;
    from = subtrahend + (to - first - shift);
    cut = from;
    while (to > first && from > subtrahend) {
        to--;
        from--;
        if (*to < *from) {
            lender = to - 1;
            while (*lender == 0) {
                lender--;
            }
            while (lender != to) {
                (*lender)--;
                *++lender += 10;
            }
        }
        *to -= *from;
    }
    /* Digits of `smaller` may be left over. One more is taken away if the first of them is below
     * 5, or if they are exactly 5 and the last digit so far is odd. In the first case it is taken
     * from the place of the first digit of `smaller`, not from the last place. */
    used = cut - subtrahend;
    if (used < smaller->used) {
        borrow = 0;
        if (*cut < 5) {
            borrow = 1;
        } else if (*cut == 5) {
            const unsigned char *stop = smaller->digitBytes + smaller->used;

            for (cut++; cut < stop; cut++) {
                if (*cut != 0) {
                    goto trim;
                }
            }
            to = first + used + shift - 1;
            if (*to & 1) {
                borrow = 1;
            }
        }
        if (borrow) {
            if (*to < 1) {
                lender = to - 1;
                while (*lender == 0) {
                    lender--;
                }
                while (lender != to) {
                    (*lender)--;
                    *++lender += 10;
                }
            }
            (*to)--;
        }
    }
trim:
    /* Drop the zeros in front, then those at the end. */
    lead = first;
    while (*lead == 0) {
        lead++;
    }
    if (lead > first) {
        dropped = lead - first;
        difference->power10 -= dropped;
        end = first + difference->used;
        for (store = first; lead < end; store++, lead++) {
            *store = *lead;
        }
        difference->used -= dropped;
    }
    start = difference->digitBytes;
    last = start + difference->used;
    while (last > start) {
        if (*--last != 0) {
            break;
        }
    }
    difference->used = last - start + 1;
}
