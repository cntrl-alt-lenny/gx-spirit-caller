#include "../game/datagrams.h"

/* The bytes that still fit into the send buffer; the headers of messages count too. */
int Gt2_GetSendBufferSpace(Gt2Connection *connection) {
    return connection->sendBuffer.size - connection->sendBuffer.len;
}
