#include "../game/datagrams.h"

extern int Gt2_HandleAck(Gt2Connection *connection, unsigned char *data, int size);
extern int Gt2_HandleTimeReply(Gt2Connection *self, unsigned char *message, int len);

/* Handles a message without a number: GT2_MESSAGE_ACK to GT2_MESSAGE_CLOSED. Any other type is
 * ignored. */
int Gt2_HandleControlMessage(Gt2Connection *connection, int type, unsigned char *packet,
                             int size) {
    unsigned char *body = packet + 3;
    int bodySize = size - 3;

    if (type == GT2_MESSAGE_ACK) {
        if (Gt2_HandleAck(connection, body, bodySize) == 0) {
            return 0;
        }
    } else if (type == GT2_MESSAGE_RESEND) {
        if (Gt2_HandleResendRequest(connection, body, bodySize) == 0) {
            return 0;
        }
    } else if (type == GT2_MESSAGE_PING) {
        if (Gt2_HandlePing(connection, packet, size) == 0) {
            return 0;
        }
    } else if (type == GT2_MESSAGE_PONG) {
        if (Gt2_HandleTimeReply(connection, body, bodySize) == 0) {
            return 0;
        }
    } else if (type == GT2_MESSAGE_CLOSED) {
        if (Gt2_HandleDisconnectNotice(connection) == 0) {
            return 0;
        }
    }
    return 1;
}
