#include "ov004_wifi.h"

/* Handle what the other console sent in the wireless data share: advance the block to send while
 * connected, or complete the handshake. */
void Ov004_HandleMovePackets(void) {
    int i;
    Packet *packet;

    for (i = 0; i < 16; i++) {
        if (gOv004_MoveWork->hasReceived[i]) {
            packet = (Packet *)((u8 *)gOv004_MoveWork->received + i * sizeof(Packet));
            if (i == 1) {
                if (gOv004_MoveWork->connected == 1) {
                    if (packet->command != 0x10) {
                        return;
                    }
                    gOv004_MoveWork->packetCount++;
                    if (!(gOv004_MoveWork->packetCount & 1)) {
                        gOv004_MoveWork->sequence++;
                        if (gOv004_MoveWork->sequence >= 0x24) {
                            gOv004_MoveWork->sequence = 0;
                        }
                    }
                } else {
                    gOv004_MoveWork->command = 0xbc;
                    if (packet->command == 0xbd) {
                        gOv004_MoveWork->connected = 1;
                        gOv004_MoveWork->sequence = 0;
                        gOv004_MoveWork->packetCount = 0;
                    }
                }
            }
        }
    }
}
