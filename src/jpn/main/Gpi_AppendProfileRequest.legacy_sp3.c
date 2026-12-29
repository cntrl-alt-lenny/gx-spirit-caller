#include "../game/profile_text.h"
#include "../game/buddy_service.h"

int Gpi_AppendProfileRequest(GpConnection **connection, int profileId, int operationId) {
    GpConnection *c = *connection;

    Gpi_AppendString(connection, &c->outputBuffer, gGpiGetProfileRequestText);
    Gpi_AppendInt(connection, &c->outputBuffer, c->sessionKey);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiProfileIdKey);
    Gpi_AppendInt(connection, &c->outputBuffer, profileId);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiRequestIdKey);
    Gpi_AppendInt(connection, &c->outputBuffer, operationId);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiProfileFinalKey);
    return GP_NO_ERROR;
}
