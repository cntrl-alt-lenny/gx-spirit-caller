#include <runtime/string.h>
#include "../game/buddy_service.h"

extern char gGpiInvalidConnectionError[], gGpiInvalidFirewallErrorText[], gGpOutOfMemoryMessage[];

/* Connects to the server and logs in; the answer goes to `callback`. The user is known by nick,
 * e-mail and password, by the unique nick and password, or by the token and its password.
 * `createUser`: make a new user first. `wait`: return when the login is finished. */
int Gpi_StartConnection(GpConnection **connection, char *nick, char *uniqueNick, char *email,
                        char *password, char *authToken, char *tokenPassword, char *cdKey,
                        int firewall, int createUser, int wait, GpCallbackFunction callback,
                        void *user) {
    GpConnection *c = *connection;
    GpLogin *login;
    GpOperation *operation;
    int result;

    if (c->connectState == GPI_DISCONNECTED) {
        result = Gpi_ResetConnection(connection);
        if (result != 0) {
            return result;
        }
    }
    if (c->connectState != GPI_NOT_CONNECTED) {
        Gpi_SetErrorString(connection, gGpiInvalidConnectionError);
        return GP_INVALID_CALL;
    }
    switch (firewall) {
    case 1:
        c->firewall = 1;
        break;
    case 0:
        c->firewall = 0;
        break;
    default:
        Gpi_SetErrorString(connection, gGpiInvalidFirewallErrorText);
        return GP_INVALID_CALL;
    }
    /* Whatever was asked for: no direct connections from buddies here. */
    c->firewall = 1;
    Gpi_CopyString(c->nick, nick, GP_NICK_SIZE);
    Gpi_CopyString(c->uniqueNick, uniqueNick, GP_UNIQUE_NICK_SIZE);
    Gpi_CopyString(c->email, email, GP_EMAIL_SIZE);
    Gpi_CopyString(c->password, password, GP_PASSWORD_SIZE);
    Gs_LowercaseString(c->email);
    login = (GpLogin *)GsMem_Alloc(sizeof(GpLogin));
    if (login == 0) {
        Gpi_SetErrorString(connection, gGpOutOfMemoryMessage);
        return GP_OUT_OF_MEMORY;
    }
    memset(login, 0, sizeof(GpLogin));
    login->createUser = createUser;
    if (*authToken != 0 && *tokenPassword != 0) {
        Gpi_CopyString(login->authToken, authToken, GP_AUTH_TOKEN_SIZE);
        Gpi_CopyString(login->tokenPassword, tokenPassword, GP_AUTH_TOKEN_SIZE);
    }
    if (cdKey != 0) {
        Gpi_CopyString(login->cdKey, cdKey, GP_CD_KEY_SIZE);
    }
    result = Gpi_AddOperation(connection, OPERATION_LOGIN, login, &operation, wait, callback, user);
    if (result != 0) {
        return result;
    }
    result = Gpi_OpenConnectionSockets(connection, operation);
    if (result != 0) {
        operation->result = result;
        Gpi_QueueOperationResult(connection, operation);
        Gpi_Disconnect(connection, 0);
        return result;
    }
    if (operation->wait != 0) {
        result = Gpi_ProcessConnection(connection, operation->id);
        if (result != 0) {
            return result;
        }
    }
    return GP_NO_ERROR;
}
