#include "../game/download_play.h"

int Mb_HasAllPieces(int child) {
    unsigned short piece = 0;

    while ((int)piece < gMbPieceSizes.count) {
        if (!(gMbParentPieceBuffer->received[child - 1] & (1 << piece))) {
            return 0;
        }
        piece++;
    }
    return 1;
}
