/* G3_MultMtx43: sends the command 0x19 and a matrix of twelve numbers to the 3D engine. */

#include "../game/display_load.h"

#define GX_FIFO 0x04000400

extern void GX_SendFifo48B(const void *src, void *dst);

void G3_MultMtx43(const void *matrix) {
    *(volatile int *)GX_FIFO = 0x19;
    GX_SendFifo48B(matrix, (void *)GX_FIFO);
}
