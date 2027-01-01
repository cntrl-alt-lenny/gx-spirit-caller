#include "game/hw_registers.h"

extern void GX_SendFifo48B(void *src, void *dst);

void G3_LoadMtx43(void *m) {
    REG_GXFIFO = 0x17;
    GX_SendFifo48B(m, (void *)REG_ADDR_GXFIFO);
}
