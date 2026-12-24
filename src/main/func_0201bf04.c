/* func_0201bf04: Copy32 into syswork + flag toggle around a callback.
 *   a = r5; w = GetSystemWork() (r4);
 *   Copy32(w+0x810, a, 0x20);   (dest, src, len)
 *   *(int*)(w+0x8e0) |= 2;
 *   StoryEvent_Prepare(a);
 *   *(int*)(w+0x8e0) &= ~2;
 *   return *(int*)(a + 8);
 */

#include <nitro/mi.h>

extern char *GetSystemWork(void);
extern void StoryEvent_Prepare(void *a);

int func_0201bf04(char *a) {
    char *w = GetSystemWork();
    Copy32(w + 0x810, a, 0x20);
    *(int *)(w + 0x8e0) |= 2;
    StoryEvent_Prepare(a);
    *(int *)(w + 0x8e0) &= ~2;
    return *(int *)(a + 8);
}
