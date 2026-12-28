#include "../game/buddy_service.h"

extern char gGpiGetProfileRequestText[];    /* \getprofile\\sesskey\ */
extern char gGpiProfileIdKey[];    /* \profileid\ */
extern char gGpiRequestIdKey[];    /* \id\ */
extern char gGpiProfileFinalKey[];    /* \final\ */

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
