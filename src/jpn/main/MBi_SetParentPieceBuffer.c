/* MBi_SetParentPieceBuffer: remembers the buffer and clears it. */
#include <nitro/mi.h>

extern void *data_021a9844;

void MBi_SetParentPieceBuffer(void *buffer) {
    data_021a9844 = buffer;
    MI_CpuFill8(buffer, 0, 0x21c);
}
