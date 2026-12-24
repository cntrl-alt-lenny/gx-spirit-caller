#include <nitro/os_sync.h>

extern int data_02101dec;
extern char gOsThreadInfo[];

int enter_computebound(void) {
    if ((unsigned int)data_02101dec >= 0x20) {
        return -1;
    }
    void *p = *(void **)(gOsThreadInfo + 4);
    int result = OS_GetThreadPriority(p);
    OS_SetThreadPriority(p, data_02101dec);
    return result;
}
