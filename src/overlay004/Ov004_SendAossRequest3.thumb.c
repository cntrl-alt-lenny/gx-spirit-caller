#pragma thumb on
#include "ov004_aoss.h"

/* Sends the last request, which has no contents. */
int Ov004_SendAossRequest3(AossPeer *peer, AossId *ids, int socket) {
    AossId id;
    AossMessage *message = (AossMessage *)gOv004_AossPacket;

    Ov004_AossMemset(message, 0, 1500);
    Ov004_AossMemcpy(&id, &ids[2], 8);
    Ov004_ScrambleAossId(&id, 8, gOv004_AossMaker, Ov004_AossStrlen(gOv004_AossMaker));
    Ov004_FillAossHeader(message, 0x3000, 0, 0, 0, 17, &id);
    Ov004_SendAossMessage(message, sizeof(AossMessage), 0, socket);
    return 0;
}
