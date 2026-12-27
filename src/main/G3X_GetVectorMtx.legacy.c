#include <nitro/types.h>
#include <nitro/mi.h>

int G3X_GetVectorMtx(int *out) {
    vu32 *gxstat = (vu32 *)0x04000600;
    if (*gxstat & 0x08000000) {
        return -1;
    }
    MI_Copy36B((const int *)0x04000680, out);
    return 0;
}
