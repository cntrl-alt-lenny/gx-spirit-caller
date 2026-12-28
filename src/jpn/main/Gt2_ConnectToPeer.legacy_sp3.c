#include "../game/datagrams.h"

extern void Gt2_UpdateSocket(Gt2Socket *socket);
extern void Gs_Sleep(unsigned int milliseconds);

/* Connects to `endpoint`, "address:port"; addresses from 224.0.0.0 on are refused. With `wait` it
 * returns when the connection is open or has failed; *out is set only if it is open. Without, *out is
 * the connection that has just been started; only then may `out` be null. Returns GT2_... */
int Gt2_ConnectToPeer(Gt2Socket *socket, Gt2Connection **out, char *endpoint, char *message,
                      int size, int timeout, Gt2Callbacks *callbacks, int wait) {
    Gt2Connection *connection;
    unsigned int address;
    unsigned short port;
    int result;
    int isDone;

    if (!Gt2_ParseEndpoint(endpoint, (int *)&address, &port) || !address || !port) {
        return GT2_BAD_ADDRESS;
    }
    if ((SWAP_BYTES_32(address) & 0xe0000000) == 0xe0000000) {
        return GT2_BAD_ADDRESS;
    }
    result = Gt2_CreateOutgoingConnection(socket, &connection, address, port);
    if (result) {
        return result;
    }
    connection->connectTimeout = timeout;
    result = Gt2_StartHandshake(connection, message, size, callbacks);
    if (result) {
        Gt2_TryRemoveConnection(connection);
        return result;
    }
    if (!wait) {
        if (out) *out = connection;
        return GT2_SUCCESS;
    }
    connection->useCount++;
    do {
        Gt2_UpdateSocket(socket);
        isDone = connection->state >= GT2_STATE_CONNECTED;
        if (!isDone) Gs_Sleep(1);
    } while (!isDone);
    connection->useCount--;
    if (connection->state == GT2_STATE_CONNECTED) *out = connection;
    return connection->connectResult;
}
