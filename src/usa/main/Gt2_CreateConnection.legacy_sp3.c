#include "../game/peer_socket.h"
#include <runtime/string.h>

#include "../game/datagrams.h"

/* Creates a connection and enters it in the socket's table. Returns GT2_... */
int Gt2_CreateConnection(Gt2Socket *socket, Gt2Connection **out, int address, unsigned short port) {
    Gt2Connection *connection = 0;

    if (Gt2_FindConnection(socket, address, port) != 0) {
        return GT2_DUPLICATE_ADDRESS;
    }
    connection = Gt2_AllocConnection();
    if (connection != 0) {
        memset(connection, 0, sizeof(Gt2Connection));
        connection->address = address;
        connection->port = port;
        connection->socket = socket;
        connection->startTime = Gs_GetMilliseconds();
        connection->lastSendTime = connection->startTime;
        connection->sendSequence = 0;
        connection->receiveSequence = 0;
        if (Gt2_AllocateBuffer((char *)&connection->receiveBuffer, socket->receiveBufferSize)
            != 0) {
            if (Gt2_AllocateBuffer((char *)&connection->sendBuffer, socket->sendBufferSize) != 0) {
                connection->earlyMessages = DArray_CreateArray(sizeof(Gt2EarlyMessage), 0x40, 0);
                if (connection->earlyMessages != 0) {
                    connection->sentMessages = DArray_CreateArray(sizeof(Gt2SentMessage), 0x40, 0);
                    if (connection->sentMessages != 0) {
                        connection->sendFilters = DArray_CreateArray(sizeof(Gt2Filter), 2, 0);
                        if (connection->sendFilters != 0) {
                            connection->receiveFilters =
                                DArray_CreateArray(sizeof(Gt2Filter), 2, 0);
                            if (connection->receiveFilters != 0) {
                                GsHash_SetItem(socket->connections, &connection);
                                *out = Gt2_FindConnection(socket, address, port);
                                if (*out != 0) {
                                    return GT2_SUCCESS;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (connection != 0) {
        GsMem_Free(connection->receiveBuffer.data);
        GsMem_Free(connection->sendBuffer.data);
        if (connection->earlyMessages != 0) {
            DArray_FreeArray(connection->earlyMessages);
        }
        if (connection->sentMessages != 0) {
            DArray_FreeArray(connection->sentMessages);
        }
        if (connection->sendFilters != 0) {
            DArray_FreeArray(connection->sendFilters);
        }
        if (connection->receiveFilters != 0) {
            DArray_FreeArray(connection->receiveFilters);
        }
        GsMem_Free(connection);
    }
    return GT2_OUT_OF_MEMORY;
}
