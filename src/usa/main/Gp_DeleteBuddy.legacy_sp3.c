#include "../game/buddy_service.h"

extern int Gpi_DeleteBuddy(GpConnection **connection, int profileId);
extern char gGpiDisconnectedError[];

int Gp_DeleteBuddy(GpConnection **connection, int profileId) {
    GpConnection *c;
    int result;

    if (connection == 0 || (c = *connection) == 0) {
        return GP_INVALID_CALL;
    }
    if (c->isIdle != 0) {
        return GP_NO_ERROR;
    }
    if (c->connectState == GPI_DISCONNECTED) {
        Gpi_SetErrorString(connection, gGpiDisconnectedError);
        return GP_INVALID_CALL;
    }
    result = Gpi_DeleteBuddy(connection, profileId);
    if (result == 0) {
        return GP_NO_ERROR;
    }
    return result;
}
