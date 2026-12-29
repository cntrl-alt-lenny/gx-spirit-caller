#include <runtime/stdio.h>
#include <runtime/string.h>
#include <runtime/string_compare.h>
#include "../game/buddy_service.h"
#include "game/types.h"

extern char gGpiErrorProfileIdKey[];    /* \pid\ */
extern char gGpiFatalKey[];    /* \fatal\ */
extern char gGpiLoginChallengeHeader[];    /* \lc\1 */
extern char gGpiLoginUnexpectedDataError[];
extern char gGpiChallengeKey[];    /* \challenge\ */
extern char gGpiLoginNewUserReplyKey[];    /* \nur\ */
extern char gGpiUserIdKey[];    /* \userid\ */
extern char gGpiLoginUnexpectedDataText[];
extern char gGpiLoginProfileIdKey[];    /* \profileid\ */
extern char gGpiLoginReplyTag[];    /* \lc\2 */
extern char gGpiLoginSessionKeyKey[];    /* \sesskey\ */
extern char gGpiLoginUniqueNickKey[];    /* \uniquenick\ */
extern char gGpiLoginLtKey[];    /* \lt\ */
extern char gGpiLoginUserFormat[];    /* %s@%s */
extern char gGpiLoginProofFormat[];    /* %s%s%s%s%s%s */
extern char gGpiLoginProofSpaces[];    /* 48 spaces */
extern char gGpiProofKey[];    /* \proof\ */
extern char gGpiServerNotAuthenticError[];
extern char gGpOutOfMemoryMessage[];

#define RETURN_ERROR(code, message) { \
    Gpi_SetError(connection, code, message); \
    Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL); \
    return GP_CONNECTION_FAILED; \
}
#define STARTS_WITH(text, start) (strncmp((u8 *)(text), (u8 *)(start), 5) == 0)

/* The steps of a login: the challenge of the server, the answer to \newuser\ if that was sent, and
 * the answer to \login\. The last has a \proof\, checked against a digest made from
 * login->passwordDigest. */
int Gpi_HandleLoginReply(GpConnection **connection, GpOperation *operation, char *line) {
    GpConnection *c = *connection;
    GpLogin *login;
    int result;
    /* One struct, for the order on the stack. */
    struct {
        GpCallback callback;
        char digest[GP_DIGEST_SIZE];
        char uniqueNick[GP_UNIQUE_NICK_SIZE];
        char value[0x200];
        char nickAndEmail[0x50];
    } work;
    char *user;

    if (Gpi_HandleServerError(connection, line, 0)) {
        if (c->errorCode == 0x106 && c->profileId != 0) {
            Gpi_RemoveProfileById(connection, c->profileId);
            c->userId = 0;
            c->profileId = 0;
        } else if (c->errorCode == 0x201) {
            if (Gpi_CopyCommandValue(line, gGpiErrorProfileIdKey, work.value, sizeof(work.value))) {
                c->profileId = atol(work.value);
            }
        }
        if (strstr((u8 *)line, (u8 *)gGpiFatalKey)) {
            Gpi_SetError(connection, c->errorCode, c->errorMessage);
            Gpi_QueueError(connection, GP_SERVER_ERROR, GP_FATAL);
            return GP_SERVER_ERROR;
        }
        Gpi_SetError(connection, c->errorCode, c->errorMessage);
        Gpi_QueueError(connection, GP_SERVER_ERROR, GP_NON_FATAL);
        return GP_SERVER_ERROR;
    }
    login = operation->data;
    switch (operation->state) {
    case LOGIN_WAIT_CHALLENGE:
        if (!STARTS_WITH(line, gGpiLoginChallengeHeader)) {
            RETURN_ERROR(GP_ERROR_UNEXPECTED_DATA, gGpiLoginUnexpectedDataError)
        }
        if (!Gpi_CopyCommandValue(line, gGpiChallengeKey, login->serverChallenge,
                                  sizeof(login->serverChallenge))) {
            RETURN_ERROR(GP_ERROR_UNEXPECTED_DATA, gGpiLoginUnexpectedDataError)
        }
        if (login->createUser) {
            result = Gpi_AppendNewUserRequest(connection, login);
            if (result) {
                return result;
            }
            operation->state = LOGIN_WAIT_NEW_USER;
        } else {
            result = Gpi_AppendLoginRequest(connection, login);
            if (result) {
                return result;
            }
            operation->state = LOGIN_WAIT_LOGIN;
        }
        break;
    case LOGIN_WAIT_NEW_USER:
        if (!STARTS_WITH(line, gGpiLoginNewUserReplyKey)) {
            RETURN_ERROR(GP_ERROR_UNEXPECTED_DATA, gGpiLoginUnexpectedDataError)
        }
        if (!Gpi_CopyCommandValue(line, gGpiUserIdKey, work.value, sizeof(work.value))) {
            RETURN_ERROR(GP_ERROR_UNEXPECTED_DATA, gGpiLoginUnexpectedDataText)
        }
        c->userId = atol(work.value);
        if (!Gpi_CopyCommandValue(line, gGpiLoginProfileIdKey, work.value, sizeof(work.value))) {
            RETURN_ERROR(GP_ERROR_UNEXPECTED_DATA, gGpiLoginUnexpectedDataText)
        }
        c->profileId = atol(work.value);
        result = Gpi_AppendLoginRequest(connection, login);
        if (result) {
            return result;
        }
        operation->state = LOGIN_WAIT_LOGIN;
        break;
    case LOGIN_WAIT_LOGIN:
        if (!STARTS_WITH(line, gGpiLoginReplyTag)) {
            RETURN_ERROR(GP_ERROR_UNEXPECTED_DATA, gGpiLoginUnexpectedDataError)
        }
        if (!Gpi_CopyCommandValue(line, gGpiLoginSessionKeyKey, work.value, sizeof(work.value))) {
            RETURN_ERROR(GP_ERROR_UNEXPECTED_DATA, gGpiLoginUnexpectedDataText)
        }
        c->sessionKey = atol(work.value);
        if (!Gpi_CopyCommandValue(line, gGpiUserIdKey, work.value, sizeof(work.value))) {
            RETURN_ERROR(GP_ERROR_UNEXPECTED_DATA, gGpiLoginUnexpectedDataText)
        }
        c->userId = atol(work.value);
        if (!Gpi_CopyCommandValue(line, gGpiLoginProfileIdKey, work.value, sizeof(work.value))) {
            RETURN_ERROR(GP_ERROR_UNEXPECTED_DATA, gGpiLoginUnexpectedDataText)
        }
        c->profileId = atol(work.value);
        if (!Gpi_CopyCommandValue(line, gGpiLoginUniqueNickKey, work.uniqueNick, sizeof(work.uniqueNick))) {
            work.uniqueNick[0] = 0;
        }
        if (!Gpi_CopyCommandValue(line, gGpiLoginLtKey, c->loginLt, sizeof(c->loginLt))) {
            c->loginLt[0] = 0;
        }
        if (login->authToken[0]) {
            user = login->authToken;
        } else if (c->uniqueNick[0]) {
            user = c->uniqueNick;
        } else {
            sprintf(work.nickAndEmail, gGpiLoginUserFormat, c->nick, c->email);
            user = work.nickAndEmail;
        }
        /* As the \response\ of the request, with the two challenges changed over. */
        sprintf(work.value, gGpiLoginProofFormat, login->passwordDigest, gGpiLoginProofSpaces, user,
                login->serverChallenge, login->clientChallenge, login->passwordDigest);
        result = Runtime_GetStringLength(work.value);
        Gs_FormatDigestHex(work.value, result, work.digest);
        if (!Gpi_CopyCommandValue(line, gGpiProofKey, work.value, sizeof(work.value))) {
            RETURN_ERROR(GP_ERROR_UNEXPECTED_DATA, gGpiLoginUnexpectedDataText)
        }
        if (memcmp(work.digest, work.value, GP_DIGEST_SIZE - 1)) {
            RETURN_ERROR(GP_ERROR_SERVER_NOT_AUTHENTIC, gGpiServerNotAuthenticError)
        }
        if (c->keepProfiles) {
            GpProfile *profile = Gpi_GetOrCreateProfile(connection, c->profileId);

            profile->profileId = c->profileId;
            profile->userId = c->userId;
        }
        c->connectState = GPI_CONNECTED;
        work.callback = operation->callback;
        if (work.callback.function) {
            GpLoginReply *reply = (GpLoginReply *)GsMem_Alloc(sizeof(GpLoginReply));

            if (!reply) {
                Gpi_SetErrorString(connection, gGpOutOfMemoryMessage);
                return GP_OUT_OF_MEMORY;
            }
            memset(reply, 0, sizeof(GpLoginReply));
            reply->profileId = c->profileId;
            reply->result = GP_NO_ERROR;
            Gpi_CopyString(reply->uniqueNick, work.uniqueNick, GP_UNIQUE_NICK_SIZE);
            result = Gpi_QueueCallback(connection, work.callback, reply, operation, CALLBACK_PLAIN);
            if (result) {
                return result;
            }
        }
        Gpi_RemoveOperation(connection, operation);
        break;
    }
    return GP_NO_ERROR;
}
