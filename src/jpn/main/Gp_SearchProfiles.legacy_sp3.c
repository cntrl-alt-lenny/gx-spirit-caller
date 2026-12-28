#include "../game/buddy_service.h"

extern char gGpNoCallbackError[];

/* Looks for profiles with all the given values; null or 0 for a value that does not matter. At
 * least one value must be given. */
int Gp_SearchProfiles(GpConnection **connection, char *nick, char *uniqueNick, char *email,
                      char *firstName, char *lastName, int icquin, int wait,
                      GpSearchCallback callback, void *user) {
    GpConnection *c;

    if (connection == 0 || (c = *connection) == 0) {
        return GP_INVALID_CALL;
    }
    if (callback == 0) {
        Gpi_SetErrorString(connection, gGpNoCallbackError);
        return GP_INVALID_CALL;
    }
    if (c->isIdle != 0) {
        GpProfileSearchReply reply = {0};

        reply.more = GP_SEARCH_COMPLETE;
        callback(connection, &reply, user);
        return GP_NO_ERROR;
    }
    return Gpi_StartProfileSearch(connection, nick, uniqueNick, email, firstName, lastName, icquin,
                                  0, wait, (GpCallbackFunction)callback, user);
}
