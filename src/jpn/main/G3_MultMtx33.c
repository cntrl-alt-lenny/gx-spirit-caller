/* G3_MultMtx33: sends the command 0x1a and a matrix of nine numbers to the 3D engine. */
#include "../game/display_load.h"
#include <nitro/mi.h>

#define GX_FIFO 0x04000400

void G3_MultMtx33(const void *matrix) {
    *(volatile int *)GX_FIFO = 0x1a;
    MI_Copy36B(matrix, (void *)GX_FIFO);
}
