/* Closes a connection that ran out of memory. Returns 0 if the other side could not be told. */
#include "game/datagrams.h"

int Gt2_CloseOutOfMemory(Gt2Connection *connection) {
    if (Gt2_NotifyPeerOfDisconnect(connection) == 0) {
        return 0;
    }
    return Gt2_CloseAndNotify(connection, GT2_OUT_OF_MEMORY, GT2_CLOSED_OUT_OF_MEMORY);
}
