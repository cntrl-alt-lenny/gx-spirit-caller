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
void Ov004_StepMoveExchange(void) {
    switch (Ov004_GetWhState()) {
    case 1:
        Ov004_OpenWhParent(4, gOv004_MoveWork->groupId + 1, gOv004_MoveWork->channel);
        break;
    case 4:
    case 5:
    case 6:
        Ov004_ExchangeMovePackets(0, gOv004_MoveWork->sequence,
                             &gOv004_MoveWork->packets[gOv004_MoveWork->sequence % LINK_PACKETS]);
        Ov004_HandleMovePackets();
        if (gOv004_MoveWork->state == LINK_FAIL) {
            return;
        }
        if (gOv004_MoveWork->retries > LINK_RETRIES_MAX) {
            gOv004_MoveWork->state = LINK_FAIL;
            return;
        }
        if (Ov004_GetMoveReply() == REPLY_NEXT || Ov004_GetMoveReply() == REPLY_READY) {
            Ov004_GetMoveReply();
            gOv004_MoveWork->state = LINK_SENDING;
            return;
        }
        if (Ov004_GetMoveReply() == REPLY_ALL_SENT) {
            gOv004_MoveWork->state = LINK_SENT;
            return;
        }
        if (Ov004_GetMoveReply() == REPLY_ERROR) {
            gOv004_MoveWork->state = LINK_FAIL;
            return;
        }
        if (Ov004_GetMoveReply() == REPLY_BREAK_OFF) {
            gOv004_MoveWork->state = LINK_BREAK_OFF;
            return;
        }
        if (Ov004_GetMoveReply() == REPLY_END) {
            gOv004_MoveWork->state = LINK_END;
            return;
        }
        if (Ov004_GetMoveReply() == REPLY_FAILED) {
            gOv004_MoveWork->state = LINK_FAIL;
            return;
        }
        if (Ov004_GetMoveReply() == REPLY_IDLE) {
            gOv004_MoveWork->state = LINK_JOINING;
            return;
        }
        if (Ov004_GetMoveReply() == REPLY_ANSWER) {
            gOv004_MoveWork->state = LINK_JOINED;
        } else {
            gOv004_MoveWork->state = LINK_UNKNOWN;
        }
        break;
    }
}
