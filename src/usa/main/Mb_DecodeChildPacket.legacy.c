/* Mb_DecodeChildPacket: takes a child's packet apart. For a piece of its request the result is the
 * whole MbRequest once all pieces are there, else 0; for the other types the caller does not use
 * it. */
#include "../game/download_play.h"

unsigned char *Mb_DecodeChildPacket(unsigned char *packet, MbReply *reply, int child) {
    unsigned char *result;

    reply->type = packet[0];
    unsigned char type = reply->type;

    switch (type) {
    case MB_REPLY_REQUEST_PIECE:
        if (Mb_HasAllPieces(child) != 0) {
            return gMbParentPieceBuffer->pieces[child - 1];
        }
        reply->body.piece.index = packet[1];
        if (reply->body.piece.index > gMbPieceSizes.count) {
            return 0;
        }
        MI_CpuCopyBytes(packet + 2, reply->body.piece.data, gMbPieceSizes.size);
        result = Mb_StoreChildPiece((unsigned char *)reply, child);
        break;

    case MB_REPLY_LAYOUT_RECEIVED:
        result = packet + 3;
        reply->body.block = packet[1] & 0xff;
        reply->body.block = reply->body.block | ((packet[2] << 8) & 0xff00);
        break;

    case MB_REPLY_WANTED_BLOCK:
        result = packet + 3;
        reply->body.block = packet[1] & 0xff;
        reply->body.block = reply->body.block | ((packet[2] << 8) & 0xff00);
        MI_CpuCopyBytes(packet + 3, reply + 1, gMbPieceSizes.size);
        result = result + gMbPieceSizes.size;
        break;

    default:
        return 0;
    }
    return result;
}
