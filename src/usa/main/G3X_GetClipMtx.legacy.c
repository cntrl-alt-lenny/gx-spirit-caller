/* Copy the sixteen matrix elements only when the result is ready. */
#include <nitro/types.h>

extern void MI_Copy64B(const void *src, void *dst);

int G3X_GetClipMtx(int *out) {
    vu32 *gxstat = (vu32 *)0x04000600;
    if (*gxstat & 0x08000000) {
        return -1;
    }
    MI_Copy64B((const int *)0x04000640, out);
    return 0;
}
