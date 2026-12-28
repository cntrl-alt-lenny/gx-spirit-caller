#include "../game/buddy_service.h"

extern char gGpiAuthAddCommand[];    /* \authadd\ */
extern char gGpiSessionKeyTag[];    /* \sesskey\ */
extern char gGpiFromProfileIdKey[];    /* \fromprofileid\ */
extern char gGpiBuddySignatureKey[];    /* \sig\ */
extern char gGpiBuddyFinalKey[];    /* \final\ */

/* Accepts the buddy request of this profile. */
int Gpi_AppendBuddyAuthorisation(GpConnection **connection, GpProfile *profile) {
    GpConnection *c = *connection;

    Gpi_AppendString(connection, &c->outputBuffer, gGpiAuthAddCommand);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiSessionKeyTag);
    Gpi_AppendInt(connection, &c->outputBuffer, c->sessionKey);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiFromProfileIdKey);
    Gpi_AppendInt(connection, &c->outputBuffer, profile->profileId);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiBuddySignatureKey);
    Gpi_AppendString(connection, &c->outputBuffer, profile->authSignature);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiBuddyFinalKey);
    return GP_NO_ERROR;
}
