#include "../game/buddy_service.h"

extern char gGpiUpdateProfileCommand[];
extern char gGpiUpdateUiCommandHeader[];
extern char gGpiProfileFinalKey[];

/* Writes the collected fields into `buffer` as \updatepro\ and \updateui\ requests. */
int Gpi_FlushProfileUpdates(GpConnection **connection, GpBuffer *buffer) {
    GpConnection *c = *connection;

    if (c->profileUpdates.len > 0) {
        Gpi_AppendString(connection, buffer, gGpiUpdateProfileCommand);
        Gpi_AppendInt(connection, buffer, c->sessionKey);
        Gpi_AppendString(connection, buffer, c->profileUpdates.buffer);
        Gpi_AppendString(connection, buffer, gGpiProfileFinalKey);
        c->profileUpdates.len = 0;
    }
    if (c->userUpdates.len > 0) {
        Gpi_AppendString(connection, buffer, gGpiUpdateUiCommandHeader);
        Gpi_AppendInt(connection, buffer, c->sessionKey);
        Gpi_AppendString(connection, buffer, c->userUpdates.buffer);
        Gpi_AppendString(connection, buffer, gGpiProfileFinalKey);
        c->userUpdates.len = 0;
    }
    return GP_NO_ERROR;
}
