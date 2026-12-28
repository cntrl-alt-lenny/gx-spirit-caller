#include "../game/datagrams.h"

void Gt2_FreeConnection(Gt2Connection *connection) {
    if (connection->firstMessage != 0) {
        GsMem_Free(connection->firstMessage);
    }
    if (connection->receiveBuffer.data != 0) {
        GsMem_Free(connection->receiveBuffer.data);
    }
    if (connection->sendBuffer.data != 0) {
        GsMem_Free(connection->sendBuffer.data);
    }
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
