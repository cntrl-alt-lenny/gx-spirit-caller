#include "ov004_wifi.h"

#define LINK_PACKETS 16
#define LINK_RETRIES_MAX 480

/* What the link does next. */
enum {
    LINK_CONNECTED = 8,
    LINK_FULL = 9,
    LINK_REQUEST = 10,
    LINK_SEND = 11,
    LINK_CONFIRM = 21,
    LINK_FINISH = 24,
    LINK_FAILED = 27,
    LINK_UNKNOWN = 31
};

/* What the other console says. */
enum {
    REPLY_IDLE = 0x00,
    REPLY_HELLO = 0x10,
    REPLY_READY = 0x20,
    REPLY_NEXT = 0x40,
    REPLY_CONFIRM = 0x50,
    REPLY_DONE = 0x60,
    REPLY_CANCEL = 0x70,
    REPLY_ANSWER = 0xbd,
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
        if (data_ov004_02293c6c->state == LINK_FAILED) {
            return;
        }
        if (data_ov004_02293c6c->retries > LINK_RETRIES_MAX) {
            data_ov004_02293c6c->state = LINK_FAILED;
            return;
        }
        if (func_ov004_021fccf4() == REPLY_HELLO || func_ov004_021fccf4() == REPLY_READY) {
            func_ov004_021fccf4();
            data_ov004_02293c6c->state = LINK_REQUEST;
            return;
        }
        if (func_ov004_021fccf4() == REPLY_NEXT) {
            data_ov004_02293c6c->state = LINK_SEND;
            return;
        }
        if (func_ov004_021fccf4() == REPLY_ERROR) {
            data_ov004_02293c6c->state = LINK_FAILED;
            return;
        }
        if (func_ov004_021fccf4() == REPLY_CONFIRM) {
            data_ov004_02293c6c->state = LINK_CONFIRM;
            return;
        }
        if (func_ov004_021fccf4() == REPLY_DONE) {
            data_ov004_02293c6c->state = LINK_FINISH;
            return;
        }
        if (func_ov004_021fccf4() == REPLY_CANCEL) {
            data_ov004_02293c6c->state = LINK_FAILED;
            return;
        }
        if (func_ov004_021fccf4() == REPLY_IDLE) {
            data_ov004_02293c6c->state = LINK_CONNECTED;
            return;
        }
        if (func_ov004_021fccf4() == REPLY_ANSWER) {
            data_ov004_02293c6c->state = LINK_FULL;
        } else {
            data_ov004_02293c6c->state = LINK_UNKNOWN;
        }
        break;
    }
}
