#include "ov004_wifi.h"

#define LINK_PACKETS 16
#define LINK_RETRIES_MAX 480

/* What the other console says. */
enum {
    REPLY_IDLE = 0x00,
    REPLY_NEXT = 0x10,      /* the packet has arrived */
    REPLY_READY = 0x20,
    REPLY_ALL_SENT = 0x40,
    REPLY_BREAK_OFF = 0x50,
    REPLY_END = 0x60,
    REPLY_FAILED = 0x70,
    REPLY_ANSWER = 0xbd,    /* to the packet that greets it */
    REPLY_ERROR = 0xff
};

/* Sends the next packet and goes on by what the other console answers. */
void func_ov004_021fd034(void) {
    switch (func_ov004_021fc2ac()) {
    case 1:
        func_ov004_021fbbbc(4, data_ov004_02293c6c->tgid + 1, data_ov004_02293c6c->channel);
        break;
    case 4:
    case 5:
    case 6:
        func_ov004_021fcdfc(0, data_ov004_02293c6c->sequence,
                            &data_ov004_02293c6c->packets[data_ov004_02293c6c->sequence % LINK_PACKETS]);
        func_ov004_021fcd0c();
        if (data_ov004_02293c6c->state == LINK_FAIL) {
            return;
        }
        if (data_ov004_02293c6c->retries > LINK_RETRIES_MAX) {
            data_ov004_02293c6c->state = LINK_FAIL;
            return;
        }
        if (func_ov004_021fccf4() == REPLY_NEXT || func_ov004_021fccf4() == REPLY_READY) {
            func_ov004_021fccf4();
            data_ov004_02293c6c->state = LINK_SENDING;
            return;
        }
        if (func_ov004_021fccf4() == REPLY_ALL_SENT) {
            data_ov004_02293c6c->state = LINK_SENT;
            return;
        }
        if (func_ov004_021fccf4() == REPLY_ERROR) {
            data_ov004_02293c6c->state = LINK_FAIL;
            return;
        }
        if (func_ov004_021fccf4() == REPLY_BREAK_OFF) {
            data_ov004_02293c6c->state = LINK_BREAK_OFF;
            return;
        }
        if (func_ov004_021fccf4() == REPLY_END) {
            data_ov004_02293c6c->state = LINK_END;
            return;
        }
        if (func_ov004_021fccf4() == REPLY_FAILED) {
            data_ov004_02293c6c->state = LINK_FAIL;
            return;
        }
        if (func_ov004_021fccf4() == REPLY_IDLE) {
            data_ov004_02293c6c->state = LINK_JOINING;
            return;
        }
        if (func_ov004_021fccf4() == REPLY_ANSWER) {
            data_ov004_02293c6c->state = LINK_JOINED;
        } else {
            data_ov004_02293c6c->state = LINK_UNKNOWN;
        }
        break;
    }
}
