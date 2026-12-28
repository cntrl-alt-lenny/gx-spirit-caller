#include "ov004_wifi.h"

/* The commands, with the names Ov004_StepMoveExchange has for the replies */
enum { REPLY_NEXT = 0x10, GREETING = 0xbc, REPLY_ANSWER = 0xbd };

/* Only console 1 is listened to. Until it has answered the greeting, we send that; after it, every
 * second "next" moves the sequence on, and it starts again after 35. */
void Ov004_HandleMovePackets(void) {
    int i;
    Packet *packet;

    for (i = 0; i < 16; i++) {
        if (gOv004_MoveWork->hasReceived[i]) {
            /* received has room for two only; written as &received[i] the code differs. */
            packet = (Packet *)((u8 *)gOv004_MoveWork->received + i * sizeof(Packet));
            if (i == 1) {
                if (gOv004_MoveWork->connected == 1) {
                    if (packet->command != REPLY_NEXT) {
                        return;
                    }
                    gOv004_MoveWork->packetCount++;
                    if (!(gOv004_MoveWork->packetCount & 1)) {
                        gOv004_MoveWork->sequence++;
                        if (gOv004_MoveWork->sequence >= 36) {
                            gOv004_MoveWork->sequence = 0;
                        }
                    }
                } else {
                    gOv004_MoveWork->command = GREETING;
                    if (packet->command == REPLY_ANSWER) {
                        gOv004_MoveWork->connected = 1;
                        gOv004_MoveWork->sequence = 0;
                        gOv004_MoveWork->packetCount = 0;
                    }
                }
            }
        }
    }
}
