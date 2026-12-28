/* Gt2_HandleServerChallenge: the reply to our challenge, with a challenge of the other side.
 * Outside GT2_STATE_SENT_CHALLENGE, with fewer than 0x40 bytes or with a wrong response the
 * connection is closed. Otherwise answer the other side's challenge, send the game's first message
 * with it, and wait to be accepted.
 */
#include "../game/datagrams.h"

extern int Gt2_CheckAuthReply(const unsigned char *a, const unsigned char *b);

int Gt2_HandleServerChallenge(Gt2Connection *connection, void *data, int size) {
    int response[9];                  /* 0x24-byte scratch at sp */

    if (connection->state != GT2_STATE_SENT_CHALLENGE) {
        return Gt2_CloseOnProtocolError(connection) != 0;
    }
    if (size < 2 * GT2_CHALLENGE_SIZE) return Gt2_CloseOnProtocolError(connection) != 0;
    if (Gt2_CheckAuthReply(data, (const unsigned char *)connection->expectedResponse) == 0) {
        return Gt2_CloseOnProtocolError(connection) != 0;
    }

    Gt2_BuildAuthReply((char *)response, (char *)data + GT2_CHALLENGE_SIZE);
    if (Gt2_SendType3With32BytePrefix(connection, response, connection->firstMessage,
                                      connection->firstMessageSize) == 0) {
        return 0;
    }

    {
        void *message = connection->firstMessage;
        if (message) {
            GsMem_Free(message);
            connection->firstMessage = 0;
        }
    }
    connection->state = GT2_STATE_SENT_RESPONSE;
    return 1;
}
