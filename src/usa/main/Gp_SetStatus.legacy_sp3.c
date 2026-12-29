#include "../game/buddy_profiles.h"
#include <nitro/types.h>
#include <runtime/string_compare.h>
#include "../game/buddy_service.h"

extern char gGpiDisconnectedError[];
extern char gGpi_SessKeyKey[];    /* \sesskey\ */
extern char gGpFinalTag[];    /* \final\ */
extern char gGpInvalidStatusStringError[];
extern char gGpInvalidLocationError[];
extern char gGpiStatusKey[];    /* \status\ */
extern char gGpStatStringKey[];    /* \statstring\ */
extern char gGpLocationStringKey[];    /* \locstring\ */

/* Tells the server what the buddies see. Backslashes in the texts become slashes, because a
 * backslash begins a key in the protocol. Nothing is sent when nothing has changed. */
int Gp_SetStatus(GpConnection **connection, int status, char *statusString, char *locationString) {
    GpConnection *c;
    char newStatus[GP_STATUS_SIZE];
    char newLocation[GP_STATUS_SIZE];
    char *p;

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
    if (statusString == 0) {
        Gpi_SetErrorString(connection, gGpInvalidStatusStringError);
        return GP_INVALID_CALL;
    }
    if (locationString == 0) {
        Gpi_SetErrorString(connection, gGpInvalidLocationError);
        return GP_INVALID_CALL;
    }
    Gpi_CopyString(newStatus, statusString, GP_STATUS_SIZE);
    if (*newStatus) {
        p = newStatus;
        do {
            if (*p == '\\') {
                *p = '/';
            }
        } while (*++p);
    }
    Gpi_CopyString(newLocation, locationString, GP_STATUS_SIZE);
    if (*newLocation) {
        p = newLocation;
        do {
            if (*p == '\\') {
                *p = '/';
            }
        } while (*++p);
    }
    if (status == c->status && strcmp((u8 *)newStatus, (u8 *)c->statusString) == 0 &&
        strcmp((u8 *)newLocation, (u8 *)c->locationString) == 0) {
        return GP_NO_ERROR;
    }
    c->status = status;
    Gpi_CopyString(c->statusString, newStatus, GP_STATUS_SIZE);
    Gpi_CopyString(c->locationString, newLocation, GP_STATUS_SIZE);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiStatusKey);
    Gpi_AppendInt(connection, &c->outputBuffer, status);
    Gpi_AppendString(connection, &c->outputBuffer, gGpi_SessKeyKey);
    Gpi_AppendInt(connection, &c->outputBuffer, c->sessionKey);
    Gpi_AppendString(connection, &c->outputBuffer, gGpStatStringKey);
    Gpi_AppendString(connection, &c->outputBuffer, newStatus);
    Gpi_AppendString(connection, &c->outputBuffer, gGpLocationStringKey);
    Gpi_AppendString(connection, &c->outputBuffer, newLocation);
    Gpi_AppendString(connection, &c->outputBuffer, gGpFinalTag);
    return GP_NO_ERROR;
}
