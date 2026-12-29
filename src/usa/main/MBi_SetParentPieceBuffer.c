/* MBi_SetParentPieceBuffer: remembers the buffer and clears it. */
#include "../game/download_play.h"
#include <nitro/mi.h>

void MBi_SetParentPieceBuffer(void *buffer) {
    gMbParentPieceBuffer = buffer;
    MI_CpuFill8(buffer, 0, 0x21c);
}
