#include "game/types.h"

enum { MAX_DIGITS = 32 };

/* A decimal number: digits[0] is the most significant of `count` digits. */
typedef struct Decimal {
    /* 0x00 */ u8 sign;
    /* 0x01 */ u8 pad1;
    /* 0x02 */ short exponent;
    /* 0x04 */ u8 count;
    /* 0x05 */ u8 digits[MAX_DIGITS];
} Decimal;

/* difference = larger - smaller, where `larger` must not be the smaller one.
 * Digits of `smaller` beyond the 32nd place only decide the rounding. */
void __minus_dec(Decimal *difference, const Decimal *larger, const Decimal *smaller) {
    int count;
    const u8 *subtrahend;
    u8 *store;
    u8 *first;
    u8 *to;
    const u8 *from;
    const u8 *cut;
    u8 *lender;
    int shift;
    int borrow;
    int used;
    u8 *end;
    u8 dropped;
    u8 *lead;
    u8 *start;
    u8 *last;

    *difference = *larger;
    if (smaller->digits[0] == 0) {
        return;
    }

    /* Pad the result with zeros down to the last place that either number has. */
    count = difference->count;
    if (count < smaller->count) {
        count = smaller->count;
    }
    shift = difference->exponent - smaller->exponent;
    count += shift;
    if (count > MAX_DIGITS) {
        count = MAX_DIGITS;
    }
    while (difference->count < count) {
        difference->digits[difference->count++] = 0;
    }

    /* Subtract from the right. `shift` is how many places `smaller` starts further right. */
    first = difference->digits;
    to = first + count;
    if (smaller->count + shift < count) {
        to = first + (smaller->count + shift);
    }
    subtrahend = smaller->digits;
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

    /* Digits of `smaller` may be left over. One more is taken away if the first of them is below 5,
     * or if they are exactly 5 and the last digit so far is odd. In the first case the library takes it
     * from the place under the first digit of `smaller`, not from the last place. */
    used = cut - subtrahend;
    if (used < smaller->count) {
        borrow = 0;
        if (*cut < 5) {
            borrow = 1;
        } else if (*cut == 5) {
            const u8 *stop = smaller->digits + smaller->count;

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
        difference->exponent -= dropped;
        end = first + difference->count;
        for (store = first; lead < end; store++, lead++) {
            *store = *lead;
        }
        difference->count -= dropped;
    }
    start = difference->digits;
    last = start + difference->count;
    while (last > start) {
        if (*--last != 0) {
            break;
        }
    }
    difference->count = last - start + 1;
}
