/* func_ov004_021fcdfc: queue this frame's packet for the wireless data share,
 * step the share, and copy out what each of the two consoles sent. */

#include "ov004_wifi.h"

void func_ov004_021fcdfc(u16 command, u16 block, const void *data) {
    u16 i;

    if (data_ov004_02293c6c->connected == 1) {
        data_ov004_02293c6c->sendPacket->command = command;
        data_ov004_02293c6c->sendPacket->block = block;
        func_02094688(data, data_ov004_02293c6c->sendPacket->data, 0x40);
    } else {
        data_ov004_02293c6c->retries++;
        data_ov004_02293c6c->sendPacket->command = 0xbc;
        data_ov004_02293c6c->sendPacket->data[0] = data_ov004_02293c6c->id;
    }

    if (func_ov004_021fc2ac() != 5) {
        return;
    }

    if (!func_ov004_021fbacc(data_ov004_02293c6c)) {
        data_ov004_02293c6c->retries += 4;
        return;
    }

    if (data_ov004_02293c6c->connected == 0) {
        data_ov004_02293c6c->retries++;
    } else {
        data_ov004_02293c6c->retries = 0;
        if (func_ov004_021fc2c0() != 3) {
            data_ov004_02293c6c->state = 0x1b;
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        void *packet = func_ov004_021fbb7c(i);

        if (packet != 0) {
            func_02094688(packet, &data_ov004_02293c6c->received[i], sizeof(Packet));
            data_ov004_02293c6c->hasReceived[i] = 1;
        } else {
            data_ov004_02293c6c->hasReceived[i] = 0;
        }
    }
}
