#include "../game/buddy_service.h"

extern char gGpiConnectionRefusedError[];
extern char gGpiConnectedAssertText[];
extern char gGpiConnectFileName[];

/* Tests whether the server has accepted the connection; the login begins then. */
int Gpi_PollServerConnect(GpConnection **connection) {
    GpConnection *c = *connection;
    int state;
    int result = Gpi_PollConnection(connection, c->socket, &state);

    if (result != 0) {
        return result;
    }
    if (state == GPI_DISCONNECTED) {
        Gpi_SetError(connection, GP_ERROR_CONNECTION_REFUSED, gGpiConnectionRefusedError);
        Gpi_QueueError(connection, GP_SERVER_ERROR, GP_FATAL);
        return GP_SERVER_ERROR;
    }
    if (state == GPI_NOT_CONNECTED) {
        return GP_NO_ERROR;
    }
    if (state != GPI_CONNECTED) {
        Assert_Fail(gGpiConnectedAssertText, gGpiConnectFileName, 0, 0x2ef);
    }
    c->connectState = GPI_NEGOTIATING;
    return GP_NO_ERROR;
}
