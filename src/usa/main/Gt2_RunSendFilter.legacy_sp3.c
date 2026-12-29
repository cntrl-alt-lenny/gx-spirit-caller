#include "../game/datagrams.h"

extern char gGt2CallbackFileName[];        /* "gt2Callback.c" */
extern char gGt2CallbackConnectionAssertText[];        /* "connection" */

/* Gives a message to be sent to send filter `index`, if there is one. Returns 0 if the socket was
 * freed afterwards, else 1. */
int Gt2_RunSendFilter(Gt2Connection *connection, int index, void *message, int size, int isReliable) {
    Gt2Filter *filter;

    if (connection == 0) {
        Assert_Fail(gGt2CallbackConnectionAssertText, gGt2CallbackFileName, 0, 0x101);
    }
    if (connection == 0) {
        return 1;
    }

    filter = DArray_GetItem(connection->sendFilters, index);
    if (filter == 0) {
        return 1;
    }

    if (size == 0 || message == 0) {
        message = 0;
        size = 0;
    }

    connection->useCount += 1;
    connection->socket->useCount += 1;
    (*filter)(connection, index, message, size, isReliable);
    connection->useCount -= 1;
    connection->socket->useCount -= 1;

    if (connection->socket->isFreePending != 0 && connection->socket->useCount == 0) {
        Gt2_FreeSocket(connection->socket);
        return 0;
    }
    return 1;
}
