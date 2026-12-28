#include "../game/datagrams.h"

/* Handles the reliable message whose turn it is. `data` and `size` are without the header. */
int Gt2_DispatchOrderedMessage(Gt2Connection *connection, int type, void *data, int size) {
    connection->receiveSequence++;

    if (type == GT2_MESSAGE_DATA) {
        if (Gt2_DeliverReliableMessage(connection, data, size) == 0) {
            return 0;
        }
    } else if (type == GT2_MESSAGE_CHALLENGE) {
        if (Gt2_HandleClientChallenge(connection, data, size) == 0) {
            return 0;
        }
    } else if (type == GT2_MESSAGE_CHALLENGE_REPLY) {
        if (Gt2_HandleServerChallenge(connection, data, size) == 0) {
            return 0;
        }
    } else if (type == GT2_MESSAGE_RESPONSE) {
        if (Gt2_HandleIncomingAuth(connection, data, size) == 0) {
            return 0;
        }
    } else if (type == GT2_MESSAGE_ACCEPT) {
        if (Gt2_HandleAcceptance(connection) == 0) {
            return 0;
        }
    } else if (type == GT2_MESSAGE_REJECT) {
        if (Gt2_HandleRejection(connection, data, size) == 0) {
            return 0;
        }
    } else if (type == GT2_MESSAGE_CLOSE) {
        if (Gt2_HandleCloseRequest(connection) == 0) {
            return 0;
        }
    }
    return 1;
}
