/* G3_MultMtx43: sends the command 0x19 and a matrix of twelve numbers to the 3D engine. */

#include "game/display_load.h"
#include "game/hw_registers.h"

extern void GX_SendFifo48B(const void *src, void *dst);

void G3_MultMtx43(const void *matrix) {
    REG_GXFIFO = 0x19;
    GX_SendFifo48B(matrix, (void *)REG_ADDR_GXFIFO);
}
