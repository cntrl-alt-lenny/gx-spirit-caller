/* func_02065ee0: lazily create a cached handle via func_020541b8 (a
 * sized allocator taking a ctor function pointer), then drive a
 * zeroed 0x40-byte local buffer + the handle through 3 more calls. */

#include "game/types.h"

extern s32 data_0219e968;
extern void func_02065f78(int *a0);

extern void func_0205407c(int a, void *buf);
extern void *DArray_GetItem(int a, int b);
extern int DArray_GetCount(int a);
extern int func_020541b8(int size, int count, void (*fn)(int *a0));

void *func_02065ee0(void)
{
    u32 buf[0x10] = {0};
    int r;

    if (data_0219e968 == 0)
        data_0219e968 = func_020541b8(0x40, 4, func_02065f78);

    func_0205407c(data_0219e968, buf);
    r = DArray_GetCount(data_0219e968);
    return DArray_GetItem(data_0219e968, r - 1);
}
