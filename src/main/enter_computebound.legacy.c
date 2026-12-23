#include <nitro/os_sync.h>

extern int data_02101ecc;
extern char data_021a63d0[];

int enter_computebound(void) {
    if ((unsigned int)data_02101ecc >= 0x20) {
        return -1;
    }
    void *p = *(void **)(data_021a63d0 + 4);
    int result = OS_GetThreadPriority(p);
    OS_SetThreadPriority(p, data_02101ecc);
    return result;
}
