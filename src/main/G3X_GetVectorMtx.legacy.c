#include "game/hw_registers.h"
#include <nitro/types.h>
#include <nitro/mi.h>

int G3X_GetVectorMtx(int *out) {
    vu32 *gxstat = (vu32 *)REG_ADDR_GXSTAT;
    if (*gxstat & GXSTAT_BUSY) {
        return -1;
    }
    MI_Copy36B((const int *)REG_ADDR_VECMTX_RESULT, out);
    return 0;
}
