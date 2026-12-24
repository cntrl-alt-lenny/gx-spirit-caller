#include "game/types.h"

enum { DIGIT_LIMIT = 32 };

/* The first of the used digits carries the highest power of ten. */
typedef struct BaseTen {
    /* 0x00 */ u8 negative;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ short power10;
    /* 0x04 */ u8 used;
    /* 0x05 */ u8 digitBytes[DIGIT_LIMIT];
} BaseTen;

/* difference = larger - smaller, where `larger` must not be the smaller one.
 * Digits of `smaller` beyond the 32nd place only decide the rounding. */
void __minus_dec(BaseTen *difference, const BaseTen *larger, const BaseTen *smaller) {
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
    if (count > DIGIT_LIMIT) {
        count = DIGIT_LIMIT;
    }
    while (difference->used < count) {
        difference->digitBytes[difference->used++] = 0;
    }

    /* Subtract from the right. `shift` is how many places `smaller` starts further right. */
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

    /* Digits of `smaller` may be left over. One more is taken away if the first of them is below 5,
     * or if they are exactly 5 and the last digit so far is odd. In the first case the library takes it
     * from the place under the first digit of `smaller`, not from the last place. */
    used = cut - subtrahend;
    if (used < smaller->used) {
        borrow = 0;
        if (*cut < 5) {
            borrow = 1;
        } else if (*cut == 5) {
            const u8 *stop = smaller->digitBytes + smaller->used;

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
