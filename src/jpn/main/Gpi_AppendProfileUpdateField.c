#include "../game/buddy_service.h"

/* Adds a key and its value to the fields that are sent with \updatepro\. */
int Gpi_AppendProfileUpdateField(GpConnection **connection, char *key, char *value) {
    GpConnection *c = *connection;
    int result = Gpi_AppendString(connection, &c->profileUpdates, key);

    if (result != 0) {
        return result;
    }
    result = Gpi_AppendString(connection, &c->profileUpdates, value);
    if (result != 0) {
        return result;
    }
    return GP_NO_ERROR;
}
