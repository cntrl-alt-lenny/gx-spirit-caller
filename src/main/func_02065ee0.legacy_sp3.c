/* func_02065ee0: lazily create a cached handle via DArray_CreateArray (a
 * sized allocator taking a ctor function pointer), then drive a
 * zeroed 0x40-byte local buffer + the handle through 3 more calls. */

#include "game/types.h"

extern void *data_0219e968;
extern void func_02065f78(int *a0);

extern void DArray_AppendItem(void *self, void *val);
extern void *DArray_GetItem(void *array, int index);
extern int DArray_GetCount(void *array);
extern void *DArray_CreateArray(int elemSize, int count, void (*extra)(int *a0));

void *func_02065ee0(void)
{
    u32 buf[0x10] = {0};
    int r;

    if (data_0219e968 == 0)
        data_0219e968 = DArray_CreateArray(0x40, 4, func_02065f78);

    DArray_AppendItem(data_0219e968, buf);
    r = DArray_GetCount(data_0219e968);
    return DArray_GetItem(data_0219e968, r - 1);
}
