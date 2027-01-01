#include "ov004_wifi.h"

/* Queue this frame's packet for the wireless data share, step the share, and copy out what each of
 * the two consoles sent. */
void Ov004_ExchangeMovePackets(u16 command, u16 block, const void *data) {
    u16 i;

    if (gOv004_MoveWork->connected == 1) {
        gOv004_MoveWork->sendPacket->command = command;
        gOv004_MoveWork->sendPacket->block = block;
        MI_CpuCopyBytes(data, gOv004_MoveWork->sendPacket->data, 0x40);
    } else {
        gOv004_MoveWork->retries++;
        gOv004_MoveWork->sendPacket->command = 0xbc;
        gOv004_MoveWork->sendPacket->data[0] = gOv004_MoveWork->id;
    }

    if (Ov004_GetWhState() != RADIO_PACKETS) {
        return;
    }

    if (!Ov004_StepWhDataSharing(gOv004_MoveWork)) {
        gOv004_MoveWork->retries += 4;
        return;
    }

    if (gOv004_MoveWork->connected == 0) {
        gOv004_MoveWork->retries++;
    } else {
        gOv004_MoveWork->retries = 0;
        if (Ov004_GetWhConnectedMask() != 3) {
            gOv004_MoveWork->state = MOVE_LINK_FAIL;
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        void *packet = Ov004_GetWhSharedData(i);

        if (packet != 0) {
            MI_CpuCopyBytes(packet, &gOv004_MoveWork->received[i], sizeof(Packet));
            gOv004_MoveWork->hasReceived[i] = 1;
        } else {
            gOv004_MoveWork->hasReceived[i] = 0;
        }
    }
}
