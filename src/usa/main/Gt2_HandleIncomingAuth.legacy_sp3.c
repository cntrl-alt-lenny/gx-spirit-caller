#include "../game/datagrams.h"

extern int Gt2_CheckAuthReply(const unsigned char *a, const unsigned char *b);
extern int Gt2_NotifyConnectionAttempt(Gt2Socket *socket, Gt2Connection *connection, int address,
                                       int port, int latency, void *message, int size);

/* GT2_MESSAGE_RESPONSE: if the response is right, the game is asked whether it accepts the
 * connection; without a function for that the connection is closed. */
int Gt2_HandleIncomingAuth(Gt2Connection *connection, char *data, int size) {
    if (connection->state != GT2_STATE_WAIT_RESPONSE) {
        return Gt2_CloseOnProtocolError(connection) != 0;
    }
    if (size < GT2_CHALLENGE_SIZE) return Gt2_CloseOnProtocolError(connection) != 0;
    if (Gt2_CheckAuthReply((const unsigned char *)data,
                           (const unsigned char *)connection->expectedResponse) == 0) {
        return Gt2_CloseOnProtocolError(connection) != 0;
    }
    if (connection->socket->connectAttempt == 0) {
        if (Gt2_NotifyPeerOfDisconnect(connection) == 0) return 0;
        Gt2_MarkConnectionClosed(connection);
        return 1;
    }
    connection->state = GT2_STATE_WAIT_DECISION;
    return Gt2_NotifyConnectionAttempt(connection->socket, connection, connection->address,
                                       connection->port,
                                       Gs_GetMilliseconds() - connection->challengeTime,
                                       data + GT2_CHALLENGE_SIZE, size - GT2_CHALLENGE_SIZE)
           != 0;
}
