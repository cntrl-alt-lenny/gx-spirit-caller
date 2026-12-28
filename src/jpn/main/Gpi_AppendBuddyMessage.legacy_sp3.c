#include "../game/buddy_service.h"

extern char gGpiBuddyMessageKey[];
extern char gGpiSessionKeyTag[];
extern char gGpiRecipientKey[];
extern char gGpiMessageKey[];
extern char gGpiBuddyFinalKey[];

int Gpi_AppendBuddyMessage(GpConnection **connection, int profileId, int type, char *text) {
    char copy[0xdb4];
    GpConnection *c = *connection;

    Gpi_CopyString(copy, text, 0xdad);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiBuddyMessageKey);
    Gpi_AppendInt(connection, &c->outputBuffer, type);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiSessionKeyTag);
    Gpi_AppendInt(connection, &c->outputBuffer, c->sessionKey);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiRecipientKey);
    Gpi_AppendInt(connection, &c->outputBuffer, profileId);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiMessageKey);
    Gpi_AppendString(connection, &c->outputBuffer, copy);
    Gpi_AppendString(connection, &c->outputBuffer, gGpiBuddyFinalKey);
    return GP_NO_ERROR;
}
