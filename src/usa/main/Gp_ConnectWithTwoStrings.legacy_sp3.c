#include "../game/profile_text.h"
#include "../game/network_text.h"

#include "../game/buddy_service.h"

/* The empty answer of an idle connection; it only matches when cleared as words. */
typedef union {
    int words[8];
    GpLoginReply reply;
} IdleReply;
int Gp_ConnectWithTwoStrings(GpConnection **connection, char *authToken, char *tokenPassword,
                             int firewall, int wait, GpLoginCallback callback, void *user) {
    GpConnection *c;
    if (connection == 0 || (c = *connection) == 0) {
        return GP_INVALID_CALL;
    }
    if (authToken == 0 || *authToken == 0) {
        return GP_INVALID_CALL;
    }
    if (tokenPassword == 0 || *tokenPassword == 0) {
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
    return Gpi_StartConnection(connection, gGpEmptyString, gGpEmptyString, gGpEmptyString,
                               gGpEmptyString, authToken, tokenPassword, 0, firewall, 0, wait,
                               (GpCallbackFunction)callback, user);
}
