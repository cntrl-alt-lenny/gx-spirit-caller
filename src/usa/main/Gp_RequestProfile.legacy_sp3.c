#include "../game/buddy_service.h"

/* The empty answer of an idle connection; it only matches when cleared as words. */
typedef union {
    int words[0x81];
    GpProfileReply reply;
} IdleReply;

extern char gGpiDisconnectedError[];
extern char gGpNoCallbackError[];

int Gp_RequestProfile(GpConnection **connection, int profileId, int useStored, int wait,
                      GpProfileCallback callback, void *user) {
    GpConnection *c;

    if (connection == 0 || (c = *connection) == 0 || profileId == 0) {
        return GP_INVALID_CALL;
    }
    if (callback == 0) {
        Gpi_SetErrorString(connection, gGpNoCallbackError);
        return GP_INVALID_CALL;
    }
    if (c->isIdle != 0) {
        IdleReply idle = {0};
        callback(connection, &idle.reply, user);
        return GP_NO_ERROR;
    }
    if (c->connectState == GPI_DISCONNECTED) {
        Gpi_SetErrorString(connection, gGpiDisconnectedError);
        return GP_INVALID_CALL;
    }
    return Gpi_RequestProfileInfo(connection, profileId, useStored, wait,
                                  (GpCallbackFunction)callback, user);
}
