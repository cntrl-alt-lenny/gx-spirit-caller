#include "../game/buddy_service.h"

extern int Gpi_SetProfileTextField(GpConnection **connection, int field, char *value);
extern char gGpiDisconnectedError[];

int Gp_SetProfileField(GpConnection **connection, int field, char *value) {
    GpConnection *c;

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
    return Gpi_SetProfileTextField(connection, field, value);
}
