#pragma thumb on
#include "ov004_aoss.h"

/* Sends the second request: the ciphers wanted. */
int Ov004_SendAossRequest2(AossPeer *peer, AossId *ids, int socket) {
    s8 checksum = 0;
    s16 size = 0;
    s16 flags = 0;
    AossId id;
    AossValueBlock block;
    AossMessage *message = (AossMessage *)gOv004_AossPacket;

    Ov004_AossMemset(&block, 0, sizeof(block));
    Ov004_AossMemset(message, 0, 1500);
    block.type = 2;
    block.pad = 0;
    block.length = Ov004_AossHtons(4);
    block.value = gOv004_AossSession.wanted;
    block.value = Ov004_AossHtonl(block.value);
    size = 8;
    Ov004_PackAossData(gOv004_AossEncrypted, message->data, &block, &size, &flags, &checksum);
    Ov004_AossMemcpy(&id, &ids[1], 8);
    if (Ov004_ScrambleAossId(&id, 8, gOv004_AossMaker, 6) != 0) {
        Ov004_SetAossError(2);
        return -1;
    }
    Ov004_FillAossHeader(message, 0x2000, size, flags, checksum, 17, &id);
    size += 24;
    Ov004_SendAossMessage(message, size, 0, socket);
    return 0;
}
