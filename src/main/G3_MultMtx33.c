/* G3_MultMtx33: sends the command 0x1a and a matrix of nine numbers to the 3D engine. */
#include "game/display_load.h"
#include "game/hw_registers.h"
#include <nitro/mi.h>

void G3_MultMtx33(const void *matrix) {
    REG_GXFIFO = 0x1a;
    MI_Copy36B(matrix, (void *)REG_ADDR_GXFIFO);
}
