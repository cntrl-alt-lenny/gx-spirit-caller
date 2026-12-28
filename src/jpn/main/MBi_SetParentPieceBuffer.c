/* MBi_SetParentPieceBuffer: remembers the buffer and clears it. */
#include <nitro/mi.h>

extern void *gMbParentPieceBuffer;

void MBi_SetParentPieceBuffer(void *buffer) {
    gMbParentPieceBuffer = buffer;
    MI_CpuFill8(buffer, 0, 0x21c);
}
