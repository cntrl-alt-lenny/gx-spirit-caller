#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

extern char gGpiDisconnectedError[];
extern char gGpi_SessKeyKey[];    /* \sesskey\ */
extern char gGpFinalTag[];    /* \final\ */
extern char gGpInvalidReasonError[];
extern char gGpAddBuddyCommand[];    /* \addbuddy\ */
extern char gGpNewProfileIdKey[];    /* \newprofileid\ */
extern char gGpiReasonKey[];    /* \reason\ */

/* Asks the player with this profile to become a buddy. `reason` is a text for them; its
 * backslashes become slashes. */
int Gp_RequestBuddy(GpConnection **connection, int profileId, char *reason) {
    GpConnection *c;
    char text[GP_REASON_SIZE];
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
    if (reason == 0) {
        Gpi_SetErrorString(connection, gGpInvalidReasonError);
        return GP_INVALID_CALL;
    }
    Gpi_CopyString(text, reason, GP_REASON_SIZE);
    if (*text) {
        p = text;
        do {
            if (*p == '\\') {
                *p = '/';
            }
        } while (*++p);
    }
    Gpi_AppendString(connection, &c->outputBuffer, gGpAddBuddyCommand);
    Gpi_AppendString(connection, &c->outputBuffer, gGpi_SessKeyKey);
    Gpi_AppendInt(connection, &c->outputBuffer, c->sessionKey);
    Gpi_AppendString(connection, &c->outputBuffer, gGpNewProfileIdKey);
    Gpi_AppendInt(connection, &c->outputBuffer, profileId);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiReasonKey);
    Gpi_AppendString(connection, &c->outputBuffer, text);
    Gpi_AppendString(connection, &c->outputBuffer, gGpFinalTag);
    return GP_NO_ERROR;
}
