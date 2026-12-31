#include "../game/buddy_service.h"

/* Adds a key and its value to the fields that are sent with \updateui\. */
int Gpi_AppendUserUpdateField(GpConnection **connection, char *key, char *value) {
    GpConnection *c = *connection;
    int result = Gpi_AppendString(connection, &c->userUpdates, key);

    if (result != 0) {
        return result;
    }
    result = Gpi_AppendString(connection, &c->userUpdates, value);
    if (result != 0) {
        return result;
    }
    return GP_NO_ERROR;
}
