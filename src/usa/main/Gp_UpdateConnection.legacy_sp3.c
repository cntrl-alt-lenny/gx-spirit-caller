#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

/* To be called again and again while there is a connection. */
int Gp_UpdateConnection(GpConnection **connection) {
    GpConnection *c;

    if (connection == 0 || (c = *connection) == 0) {
        return GP_INVALID_CALL;
    }
    if (c->isIdle != 0) {
        return GP_NO_ERROR;
    }
    return Gpi_ProcessConnection(connection, 0);
}
