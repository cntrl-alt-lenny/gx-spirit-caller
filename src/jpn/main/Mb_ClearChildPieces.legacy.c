#include <nitro/mi.h>

#include "../game/download_play.h"

/* Forgets the request pieces of a child (1 to 15). */
void Mb_ClearChildPieces(int child) {
    MbPieces *buffer = gMbParentPieceBuffer;
    int index;

    if (buffer == 0) {
        return;
    }
    index = child - 1;
    MI_CpuFill8(buffer->pieces[index], 0, MB_REQUEST_ROOM);
    gMbParentPieceBuffer->received[index] = 0;
}
