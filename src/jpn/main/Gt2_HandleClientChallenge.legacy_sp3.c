#include "../game/datagrams.h"

/* The first message of an incoming connection, a challenge: answer it with the response and a
 * challenge of our own. */
int Gt2_HandleClientChallenge(Gt2Connection *connection, void *data, int size) {
    char response[GT2_CHALLENGE_SIZE];
    char challenge[GT2_CHALLENGE_SIZE];
    int state;

    state = connection->state;
    if (state != GT2_STATE_WAIT_CHALLENGE) {
        return Gt2_CloseOnProtocolError(connection) != 0;
    }
    if (size < GT2_CHALLENGE_SIZE) {
        return Gt2_CloseOnProtocolError(connection) != 0;
    }

    Gt2_BuildAuthReply(response, data);
    Gt2_MakeChallenge((unsigned char *)challenge);
    Gt2_BuildAuthReply(connection->expectedResponse, challenge);
    if (Gt2_SendServerChallenge(connection, response, challenge) == 0) {
        return 0;
    }
    connection->state = GT2_STATE_WAIT_RESPONSE;
    return 1;
}
