#include "../game/peer_socket.h"
#include "../game/datagrams.h"

/* Sends the game's data, reliably or not. */
int Gt2_SendPayload(Gt2Connection *connection, void *message, int size, int isReliable) {
    if (isReliable) {
        return Gt2_SendReliableData(connection, message, size);
    }
    return Gt2_SendUnreliableData(connection, message, size);
}
