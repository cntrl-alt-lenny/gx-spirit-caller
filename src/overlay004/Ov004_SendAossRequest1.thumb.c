#pragma thumb on
#include "ov004_aoss.h"

/* Sends the first request: who is asking. */
int Ov004_SendAossRequest1(AossPeer *peer, AossId *ids, int socket) {
    s8 checksum = 0;
    s16 size = 0;
    s16 flags = 0;
    AossId id;
    AossMessage *message = (AossMessage *)gOv004_AossPacket;
    AossBlock *block;
    u8 *data;

    Ov004_AossMemset(message, 0, 1500);
    block = Ov004_AossMalloc(0x210);
    if (block == 0) {
        Ov004_SetAossError(2);
        return -1;
    }
    Ov004_AossMemset(block, 0, 0x210);
    data = message->data;
    Ov004_AossMemcpy(&gOv004_AossPeerId, ids, 8);
    Ov004_AossMemcpy(&id, &gOv004_AossPeerId, 8);
    size = Ov004_WriteAossUserItems(block->data);
    if (size < 0) {
        Ov004_SetAossError(3);
        if (block != 0) {
            Ov004_AossFree(block);
        }
        return -1;
    }
    block->type = 0;
    block->length = Ov004_AossHtons(size);
    size += 4;
    Ov004_PackAossData(0, data, block, &size, &flags, &checksum);
    flags |= 0x10;
    if (Ov004_ScrambleAossId(&id, 8, gOv004_AossMaker, 6) != 0) {
        Ov004_SetAossError(2);
        if (block != 0) {
            Ov004_AossFree(block);
        }
        return -1;
    }
    Ov004_FillAossHeader(message, 0x1000, size, flags, checksum, 17, &id);
    size += 24;
    Ov004_SendAossMessage(message, size, 0xff, socket);
    if (block != 0) {
        Ov004_AossFree(block);
    }
    return 0;
}
