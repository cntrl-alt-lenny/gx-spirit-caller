/* func_ov004_021fcd0c: handle what the other console sent in the wireless data
 * share: advance the block to send while connected, or complete the handshake. */

#include "ov004_wifi.h"

void func_ov004_021fcd0c(void) {
    int i;
    Packet *packet;

    for (i = 0; i < 16; i++) {
        if (data_ov004_02293c6c->hasReceived[i]) {
            packet = (Packet *)((u8 *)data_ov004_02293c6c->received + i * sizeof(Packet));
            if (i == 1) {
                if (data_ov004_02293c6c->connected == 1) {
                    if (packet->command != 0x10) {
                        return;
                    }
                    data_ov004_02293c6c->packetCount++;
                    if (!(data_ov004_02293c6c->packetCount & 1)) {
                        data_ov004_02293c6c->sequence++;
                        if (data_ov004_02293c6c->sequence >= 0x24) {
                            data_ov004_02293c6c->sequence = 0;
                        }
                    }
                } else {
                    data_ov004_02293c6c->command = 0xbc;
                    if (packet->command == 0xbd) {
                        data_ov004_02293c6c->connected = 1;
                        data_ov004_02293c6c->sequence = 0;
                        data_ov004_02293c6c->packetCount = 0;
                    }
                }
            }
        }
    }
}
