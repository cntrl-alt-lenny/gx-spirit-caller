/* Runtime_SortArray: the C library's qsort, a heap sort. The epilogue after the
 * endless loop (0x020a9820) is unreachable. */
#include "../game/runtime_state.h"

typedef unsigned int u32;

/* The heap counts its items from 1. */
#define ITEM(i) ((char *)base + size * ((i) - 1))

static inline void swap(char *a, char *b, u32 n) {
    char t;
    while (n != 0) {
        t = *a;
        *a++ = *b;
        *b++ = t;
        --n;
    }
}

void Runtime_SortArray(void *base, u32 count, u32 size, int (*compare)(const void *, const void *)) {
    u32 l, r, j;
    char *lp, *rp, *ip, *jp, *kp;
    if (count < 2) {
        return;
    }
    r = count;
    l = (r >> 1) + 1;
    lp = ITEM(l);
    rp = ITEM(r);
    for (;;) {
        if (l > 1) {
            l--;
            lp -= size;
        } else {
            swap(lp, rp, size);
            if (--r == 1) {
                return;
            }
            rp -= size;
        }
        j = l;
        jp = ITEM(j);
        while (j * 2 <= r) {
            j *= 2;
            ip = jp;
            jp = ITEM(j);
            if (j < r) {
                kp = jp + size;
                if (compare(jp, kp) < 0) {
                    j++;
                    jp = kp;
                }
            }
            if (compare(ip, jp) < 0) {
                swap(ip, jp, size);
            } else {
                break;
            }
        }
    }
}
