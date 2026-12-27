/* DArray_RemoveSlot: remove element b from an array-backed struct a,
 * range-check-asserting first, sliding the tail down via memmove
 * when b isn't the last element, then decrementing the count.
 */

#include <runtime/string.h>

struct S02053eb4 {
    int count;    /* 0x0 */
    unsigned char pad_04[0x8 - 0x4];
    int elemSize;  /* 0x8 */
};

extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void *DArray_GetItem(struct S02053eb4 *array, int index);
extern char data_020ffa24[];
extern char data_020ffa30[];

void DArray_RemoveSlot(struct S02053eb4 *a, int b) {
    int countMinus1;
    void *p1;
    void *p2;

    if (b < 0 || b >= a->count) {
        Assert_Fail(data_020ffa30, data_020ffa24, 0, 0xc0);
    }

    countMinus1 = a->count - 1;
    if (b < countMinus1) {
        p1 = DArray_GetItem(a, b);
        p2 = DArray_GetItem(a, b + 1);
        memmove(p1, p2, a->elemSize * (countMinus1 - b));
    }

    a->count = a->count - 1;
}
