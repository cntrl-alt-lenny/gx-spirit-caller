#include "../game/datagrams.h"

/* Sends the response to the other side's challenge together with a challenge of our own, and notes
 * the time to measure how long the answer takes. */
int Gt2_SendServerChallenge(Gt2Connection *connection, char *response, char *challenge) {
    int isClosed;

    if (Gt2_BeginReliableMessage(connection, GT2_MESSAGE_CHALLENGE_REPLY,
                                 GT2_HEADER_SIZE + 2 * GT2_CHALLENGE_SIZE, &isClosed)
        == 0) {
        return 0;
    }
    if (isClosed != 0) {
        return 1;
    }
    Gt2_AppendBytes(&connection->sendBuffer, response, GT2_CHALLENGE_SIZE);
    Gt2_AppendBytes(&connection->sendBuffer, challenge, GT2_CHALLENGE_SIZE);
    if (Gt2_SendLastQueuedMessage(connection) == 0) {
        return 0;
    }
    connection->challengeTime = connection->lastSendTime;
    return 1;
}
