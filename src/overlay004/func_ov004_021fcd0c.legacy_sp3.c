/* func_ov004_021fcd0c: handle what the other console sent in the wireless data
 * share: advance the block to send while connected, or complete the handshake. */

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 command;
    u16 block;
    u8 data[0x40];
} Packet;

typedef struct {
    u8 sendBuffer[0x100];
    u8 receiveBuffer[0x100];
    u16 sendBlock;
    u16 sendCommand;
    unsigned int timeout;
    int hasReceived[16];
    u8 unk_248[0x848];
    u8 state;
    u8 prevState;
    u8 id;
    u8 connected;
    int frameCount;
} ShareWork;

extern ShareWork *data_ov004_02293c6c;

void func_ov004_021fcd0c(void) {
    int i;
    Packet *packet;

    for (i = 0; i < 16; i++) {
        if (data_ov004_02293c6c->hasReceived[i]) {
            packet = (Packet *)(data_ov004_02293c6c->receiveBuffer + i * sizeof(Packet));
            if (i == 1) {
                if (data_ov004_02293c6c->connected == 1) {
                    if (packet->command != 0x10) {
                        return;
                    }
                    data_ov004_02293c6c->frameCount++;
                    if (!(data_ov004_02293c6c->frameCount & 1)) {
                        data_ov004_02293c6c->sendBlock++;
                        if (data_ov004_02293c6c->sendBlock >= 0x24) {
                            data_ov004_02293c6c->sendBlock = 0;
                        }
                    }
                } else {
                    data_ov004_02293c6c->sendCommand = 0xbc;
                    if (packet->command == 0xbd) {
                        data_ov004_02293c6c->connected = 1;
                        data_ov004_02293c6c->sendBlock = 0;
                        data_ov004_02293c6c->frameCount = 0;
                    }
                }
            }
        }
    }
}
