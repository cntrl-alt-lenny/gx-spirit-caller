/* Copy the sixteen matrix elements only when the result is ready. */
#include "game/hw_registers.h"
#include <nitro/types.h>

extern void MI_Copy64B(const void *src, void *dst);

int G3X_GetClipMtx(int *out) {
    vu32 *gxstat = (vu32 *)REG_ADDR_GXSTAT;
    if (*gxstat & GXSTAT_BUSY) {
        return -1;
    }
    MI_Copy64B((const int *)REG_ADDR_CLIPMTX_RESULT, out);
    return 0;
}
