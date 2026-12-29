#include "../game/download_play.h"

unsigned char *Mb_StoreChildPiece(unsigned char *reply, int child) {
    MbReply *packet = (MbReply *)reply;
    unsigned char piece;
    int index;
    unsigned char *pieces;

    if (gMbParentPieceBuffer == 0) {
        return 0;
    }
    piece = packet->body.piece.index;
    if (piece > gMbPieceSizes.count) {
        return 0;
    }
    index = child - 1;
    pieces = gMbParentPieceBuffer->pieces[index];
    MI_CpuCopyBytes(packet->body.piece.data, pieces + piece * gMbPieceSizes.size, gMbPieceSizes.size);
    gMbParentPieceBuffer->received[index] |= 1 << piece;
    if (Mb_HasAllPieces(child)) {
        return gMbParentPieceBuffer->pieces[index];
    }
    return 0;
}
