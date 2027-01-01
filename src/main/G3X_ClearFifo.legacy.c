#include "game/display_load.h"
#include "game/hw_registers.h"

extern void GXi_NopClearFifo128_(void *reg);

void G3X_ClearFifo(void) {
    GXi_NopClearFifo128_((void *)REG_ADDR_GXFIFO);
    while (REG_GXSTAT & GXSTAT_BUSY) {
    }
}
