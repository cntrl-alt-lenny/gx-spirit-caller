/* Mb_SetPieceSizes: a piece is a child's packet without its type and the piece's number. */
#include "../game/download_play.h"

void Mb_SetPieceSizes(int childPacketSize) {
    int size = childPacketSize - 2;

    gMbPieceSizes.size = size;
    gMbPieceSizes.count = MB_REQUEST_ROOM / size;
    gMbPieceSizes.total = MB_REQUEST_ROOM;
}
