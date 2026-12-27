/* DArray_InsertItem: insert val into arr at idx, shifting later elements up.
 * Asserts 0 <= idx <= arr->count. Grows the array if count==cap. Shifts
 * [idx, count) up by one slot via memmove (memmove-like) before
 * storing val at idx via func_02054218. */
#include <runtime/string.h>

extern char data_020ffa24[];
extern char data_020ffa5c[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void *DArray_GetItem(void *array, int index);
extern void  func_02054218(void *arr, void *val, int idx);
extern void  func_02054244(void *arr);                    /* grow */

typedef struct {
    volatile int count;  /* +0x00 */
    int cap;             /* +0x04 */
    int elemsize;        /* +0x08 */
} Arr02053fc4;

void DArray_InsertItem(Arr02053fc4 *arr, void *val, int idx)
{
    int last;
    void *dst;

    if (!(idx >= 0 && idx <= arr->count)) {
        Assert_Fail(data_020ffa5c, data_020ffa24, 0, 0xa7);
    }

    if (arr->count == arr->cap) {
        func_02054244(arr);
    }

    arr->count++;
    last = arr->count - 1;
    if (idx < last) {
        dst = DArray_GetItem(arr, idx + 1);
        memmove(dst, DArray_GetItem(arr, idx),
                      arr->elemsize * (last - idx));
    }
    func_02054218(arr, val, idx);
}
