#include "../game/datagrams.h"

extern void Gt2_WriteBigEndian16(char *p, int idx, int hw);

/* Sends a message again, with the number that is expected next now. */
int Gt2_ResendMessage(Gt2Connection *connection, Gt2SentMessage *message) {
    Gt2_WriteBigEndian16(connection->sendBuffer.data, message->offset + 5,
                         connection->receiveSequence);
    if (Gt2_SendToPeer(connection, connection->sendBuffer.data + message->offset, message->size)
        == 0) {
        return 0;
    }
    message->sentTime = connection->lastSendTime;
    if (((unsigned char *)connection->sendBuffer.data)[message->offset + 2]
        == GT2_MESSAGE_CHALLENGE_REPLY) {
        connection->challengeTime = connection->lastSendTime;
    }
    return 1;
}
