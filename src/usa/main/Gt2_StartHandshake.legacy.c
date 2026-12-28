#include <runtime/string.h>

#include "../game/datagrams.h"

/* Starts an outgoing connection: keeps the game's first message until it can be sent, sets the
 * callbacks (null: none) and sends a challenge. Returns GT2_OUT_OF_MEMORY, else GT2_SUCCESS, even
 * if the challenge could not be sent. */
int Gt2_StartHandshake(Gt2Connection *connection, char *message, int size,
                       Gt2Callbacks *callbacks) {
    unsigned char challenge[GT2_CHALLENGE_SIZE + 1];

    Gt2_NormalisePayload(&message, &size);
    if (size > 0) {
        connection->firstMessage = GsMem_Alloc(size);
        if (connection->firstMessage == 0) {
            return GT2_OUT_OF_MEMORY;
        }
        memcpy(connection->firstMessage, message, size);
        connection->firstMessageSize = size;
    }

    if (callbacks != 0) {
        connection->callbacks = *callbacks;
    }

    Gt2_MakeChallenge(challenge);
    Gt2_BuildAuthReply(connection->expectedResponse, (char *)challenge);
    Gt2_SendInitialChallenge(connection, challenge);
    connection->state = GT2_STATE_SENT_CHALLENGE;
    return GT2_SUCCESS;
}
