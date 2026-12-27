/* DArray_InsertItem: insert val into arr at idx, shifting later elements up.
 * Asserts 0 <= idx <= arr->count. Grows the array if count==cap. Shifts
 * [idx, count) up by one slot via memmove (memmove-like) before
 * storing val at idx via func_0205428c. */
#include <runtime/string.h>

extern char data_020ffb04[];
extern char data_020ffb3c[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void *DArray_GetItem(void *array, int index);
extern void  func_0205428c(void *arr, void *val, int idx);
extern void  func_020542b8(void *arr);                    /* grow */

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
        Assert_Fail(data_020ffb3c, data_020ffb04, 0, 0xa7);
    }

    if (arr->count == arr->cap) {
        func_020542b8(arr);
    }

    arr->count++;
    last = arr->count - 1;
    if (idx < last) {
        dst = DArray_GetItem(arr, idx + 1);
        memmove(dst, DArray_GetItem(arr, idx),
                      arr->elemsize * (last - idx));
    }
    func_0205428c(arr, val, idx);
}
