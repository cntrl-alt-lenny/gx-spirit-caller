#include "../game/buddy_profiles.h"
#include <runtime/stdio.h>
#include <runtime/string.h>
#include <runtime/string_compare.h>
#include "../game/buddy_service.h"
#include "game/types.h"

/* The answers for the callback. SEARCH_PROFILES has GpProfileSearchReply. */
typedef struct {
    int result;
    char email[GP_EMAIL_SIZE];
    int isValid;
} EmailValidReply;

typedef struct {
    int result;
    char email[GP_EMAIL_SIZE];
    int count;
    char **nicks;
    char **uniqueNicks;
} NicksReply;

typedef struct {
    int profileId;
    char nick[GP_NICK_SIZE];
    int statusCode;
    char status[GP_STATUS_SIZE];
} ProductPlayer;            /* 0x128 bytes */

typedef struct {
    int result;
    int productId;
    int count;
    ProductPlayer *players;
} ProductPlayersReply;

typedef struct {
    int result;             /* the error number of the server, or 0 */
    int profileId;
} UserReply;

typedef struct {
    int result;
    int count;
    GpProfileMatch *profiles;
} OthersReply;

typedef struct {
    int result;
    int numSuggestedNicks;
    char **suggestedNicks;
} UniqueNicksReply;

extern char gGpiOutOfMemoryText[], gGpiSearchFileName[], gGpiSearchConnectionName[], gGpiSearchConnectError[];
extern char gGpiSearchReadErrorMessage[], gGpiSearchReadError[];
extern char gGsGameName[];    /* the name of the game for the service */
/* Keys that are sent */
extern char gGpiSearchCommandKey[];    /* \search\ */
extern char gGpiSessKeyKey[];    /* \sesskey\ */
extern char gGpiSearchProfileIdKey[];    /* \profileid\ */
extern char gGpiSearchNamespaceIdKey[];    /* \namespaceid\ */
extern char gGpiSearchNickKey[];    /* \nick\ */
extern char gGpiSearchUniqueNickKey[];    /* \uniquenick\ */
extern char gGpiSearchEmailKey[];    /* \email\ */
extern char gGpiSearchFirstNameKey[];    /* \firstname\ */
extern char gGpiSearchLastNameKey[];    /* \lastname\ */
extern char gGpiSearchIcqUinKey[];    /* \icquin\ */
extern char gGpiSearchSkipKey[];    /* \skip\ */
extern char gGpiSearchValidRequest[];    /* \valid\ */
extern char gGpiNicksCommand[];    /* \nicks\ */
extern char gGpiSearchPassKey[];    /* \pass\ */
extern char gGpiPlayerMatchCommand[];    /* \pmatch\ */
extern char gGpiSearchProductPlayersIdKey[];    /* \productid\ */
extern char gGpiSearchCheckRequest[];    /* \check\ */
extern char gGpiSearchNewUserKey[];    /* \newuser\ */
extern char gGpiSearchNewUserProductIdKey[];    /* \productID\ */
extern char gGpiSearchCdKeyKey[];    /* \cdkey\ */
extern char gGpiOthersCommand[];    /* \others\ */
extern char gGpiUniqueSearchRequest[];    /* \uniquesearch\ */
extern char gGpiPreferredNickKey[];    /* \preferrednick\ */
extern char gGpiSearchZeroText[];    /* 0 */
extern char gGpiSearchGameNameKey[];    /* \gamename\ */
extern char gGpiSearchFinalTag[];    /* \final\ */
/* Keys that are received */
extern char gGpiSearchResultsDoneKey[];    /* bsrdone */
extern char gGpiSearchReplyMoreKey[];    /* more */
extern char gGpiSearchResultKey[];    /* bsr */
extern char gGpiSearchNickReplyKey[];    /* nick */
extern char gGpiSearchUniqueNickReplyKey[];    /* uniquenick */
extern char gGpiFirstNameField[];    /* firstname */
extern char gGpiSearchLastNameReplyKey[];    /* lastname */
extern char gGpiSearchEmailField[];    /* email */
extern char gGpiEmailValidReplyKey[];    /* vr */
extern char gGpiSearchNrKey[];    /* nr */
extern char gGpiNicksDoneKey[];    /* ndone */
extern char gGpiPlayerSearchDoneKey[];    /* psrdone */
extern char gGpiSearchPlayerKey[];    /* psr */
extern char gGpiSearchReplyStatusKey[];    /* status */
extern char gGpiSearchStatusCodeKey[];    /* statuscode */
extern char gGpiSearchCurReplyKey[];    /* cur */
extern char gGpiSearchPidKey[];    /* \pid\ */
extern char gGpiSearchNewUserReplyKey[];    /* nur */
extern char gGpiOthersReplyKey[];    /* others */
extern char gGpiSearchOthersDoneKey[];    /* odone */
extern char gGpiSearchOtherKey[];    /* o */
extern char gGpiSearchReplyFirstNameKey[];    /* first */
extern char gGpiLastNameField[];    /* last */
extern char gGpiSuggestedNicksReplyKey[];    /* us */
extern char gGpiSearchSuggestionsDoneKey[];    /* usdone */
extern char gGpiNickCountAssertText[];

#define SEND_TEXT(text) Gpi_AppendString(connection, &search->outputBuffer, text)
#define SEND_NUMBER(number) Gpi_AppendInt(connection, &search->outputBuffer, number)
#define IS_TEXT(text, other) (strcmp((u8 *)(text), (u8 *)(other)) == 0)
#define READ_FIELD() { \
    result = Gpi_ReadNextField(connection, search->inputBuffer.buffer, &offset, key, value); \
    if (result != 0) { \
        return result; \
    } \
}
#define QUEUE_REPLY(callback, reply, kind) { \
    result = Gpi_QueueCallback(connection, callback, reply, operation, kind); \
    if (result != 0) { \
        return result; \
    } \
}
#define RETURN_OUT_OF_MEMORY { \
    Gpi_SetErrorString(connection, gGpiOutOfMemoryText); \
    return GP_OUT_OF_MEMORY; \
}
#define RETURN_UNEXPECTED_DATA { \
    Gpi_SetError(connection, GP_ERROR_UNEXPECTED_DATA, gGpiSearchReadError); \
    Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL); \
    return GP_CONNECTION_FAILED; \
}

/* One step of a request to the search server, or all of them if the caller waits: when connected,
 * send it; when the whole answer is here, read it. SEARCH_PROFILES calls the game's function at
 * once, which may stop the search; the other searches queue their answer. */
int Gpi_ProcessSearchOperation(GpConnection **connection, GpOperation *operation) {
    int isSearchDone;
    GpConnection *c = *connection;
    GpSearch *search = operation->data;
    ProductPlayersReply *playersReply;
    OthersReply *othersReply;
    int isOthersDone;
    int isPlayersDone;
    int isMatchDone;
    GpProfileMatch *match;
    int again;
    int result, state, offset;
    GpCallback onProfiles;
    int bytesRead, isClosed;
    GpCallback onUniqueNicks;
    GpCallback onOthers;
    GpCallback onNewUser;
    GpCallback onCheckUser;
    GpCallback onPlayers;
    GpCallback onNicks;
    GpCallback onEmailValid;
    char key[0x200], value[0x200];

    if (operation->wait) {
        again = 1;
    } else {
        again = 0;
    }

    do {
        result = Gpi_FlushOutputBuffer(connection, search->socket, &search->outputBuffer, &isClosed,
                                       1, gGpiSearchConnectionName);
        if (result != 0) {
            return result;
        }
        if (operation->state == SEARCH_CONNECTING) {
            result = Gpi_PollConnection(connection, search->socket, &state);
            if (result != 0) {
                return result;
            }
            if (state == GPI_DISCONNECTED) {
                Gpi_SetError(connection, GP_ERROR_SEARCH_CONNECTION, gGpiSearchConnectError);
                Gpi_QueueError(connection, GP_SERVER_ERROR, GP_NON_FATAL);
                return GP_SERVER_ERROR;
            }
            if (state == GPI_CONNECTED) {
                if (search->type == SEARCH_PROFILES) {
                    SEND_TEXT(gGpiSearchCommandKey);
                    SEND_TEXT(gGpiSessKeyKey);
                    SEND_NUMBER(c->sessionKey);
                    SEND_TEXT(gGpiSearchProfileIdKey);
                    SEND_NUMBER(c->profileId);
                    SEND_TEXT(gGpiSearchNamespaceIdKey);
                    SEND_NUMBER(c->namespaceId);
                    if (search->nick[0] != 0) {
                        SEND_TEXT(gGpiSearchNickKey);
                        SEND_TEXT(search->nick);
                    }
                    if (search->uniqueNick[0] != 0) {
                        SEND_TEXT(gGpiSearchUniqueNickKey);
                        SEND_TEXT(search->uniqueNick);
                    }
                    if (search->email[0] != 0) {
                        SEND_TEXT(gGpiSearchEmailKey);
                        SEND_TEXT(search->email);
                    }
                    if (search->firstName[0] != 0) {
                        SEND_TEXT(gGpiSearchFirstNameKey);
                        SEND_TEXT(search->firstName);
                    }
                    if (search->lastName[0] != 0) {
                        SEND_TEXT(gGpiSearchLastNameKey);
                        SEND_TEXT(search->lastName);
                    }
                    if (search->icquin != 0) {
                        SEND_TEXT(gGpiSearchIcqUinKey);
                        SEND_NUMBER(search->icquin);
                    }
                    if (search->skip > 0) {
                        SEND_TEXT(gGpiSearchSkipKey);
                        SEND_NUMBER(search->skip);
                    }
                } else if (search->type == SEARCH_EMAIL_VALID) {
                    SEND_TEXT(gGpiSearchValidRequest);
                    SEND_TEXT(gGpiSearchEmailKey);
                    SEND_TEXT(search->email);
                } else if (search->type == SEARCH_NICKS) {
                    SEND_TEXT(gGpiNicksCommand);
                    SEND_TEXT(gGpiSearchEmailKey);
                    SEND_TEXT(search->email);
                    SEND_TEXT(gGpiSearchPassKey);
                    SEND_TEXT(search->password);
                    SEND_TEXT(gGpiSearchNamespaceIdKey);
                    SEND_NUMBER(c->namespaceId);
                } else if (search->type == SEARCH_PRODUCT_PLAYERS) {
                    SEND_TEXT(gGpiPlayerMatchCommand);
                    SEND_TEXT(gGpiSessKeyKey);
                    SEND_NUMBER(c->sessionKey);
                    SEND_TEXT(gGpiSearchProfileIdKey);
                    SEND_NUMBER(c->profileId);
                    SEND_TEXT(gGpiSearchProductPlayersIdKey);
                    SEND_NUMBER(search->productId);
                } else if (search->type == SEARCH_CHECK_USER) {
                    SEND_TEXT(gGpiSearchCheckRequest);
                    SEND_TEXT(gGpiSearchNickKey);
                    SEND_TEXT(search->nick);
                    SEND_TEXT(gGpiSearchEmailKey);
                    SEND_TEXT(search->email);
                    SEND_TEXT(gGpiSearchPassKey);
                    SEND_TEXT(search->password);
                } else if (search->type == SEARCH_NEW_USER) {
                    SEND_TEXT(gGpiSearchNewUserKey);
                    SEND_TEXT(gGpiSearchNickKey);
                    SEND_TEXT(search->nick);
                    SEND_TEXT(gGpiSearchEmailKey);
                    SEND_TEXT(search->email);
                    SEND_TEXT(gGpiSearchPassKey);
                    SEND_TEXT(search->password);
                    SEND_TEXT(gGpiSearchNewUserProductIdKey);
                    SEND_NUMBER(c->productId);
                    SEND_TEXT(gGpiSearchNamespaceIdKey);
                    SEND_NUMBER(c->namespaceId);
                    SEND_TEXT(gGpiSearchUniqueNickKey);
                    SEND_TEXT(search->uniqueNick);
                    if (search->cdKey[0] != 0) {
                        SEND_TEXT(gGpiSearchCdKeyKey);
                        SEND_TEXT(search->cdKey);
                    }
                } else if (search->type == SEARCH_OTHERS) {
                    SEND_TEXT(gGpiOthersCommand);
                    SEND_TEXT(gGpiSessKeyKey);
                    SEND_NUMBER(c->sessionKey);
                    SEND_TEXT(gGpiSearchProfileIdKey);
                    SEND_NUMBER(c->profileId);
                    SEND_TEXT(gGpiSearchNamespaceIdKey);
                    SEND_NUMBER(c->namespaceId);
                } else if (search->type == SEARCH_UNIQUE_NICKS) {
                    SEND_TEXT(gGpiUniqueSearchRequest);
                    SEND_TEXT(gGpiPreferredNickKey);
                    SEND_TEXT(search->uniqueNick);
                    SEND_TEXT(gGpiSearchNamespaceIdKey);
                    SEND_NUMBER(c->namespaceId);
                } else {
                    Assert_Fail(gGpiSearchZeroText, gGpiSearchFileName, 0, 0x275);
                }
                SEND_TEXT(gGpiSearchGameNameKey);
                SEND_TEXT(gGsGameName);
                SEND_TEXT(gGpiSearchFinalTag);
                operation->state = SEARCH_WAIT_ANSWER;
            }
        } else if (operation->state == SEARCH_WAIT_ANSWER) {
            result = Gpi_FillInputBuffer(connection, search->socket, &search->inputBuffer,
                                         &bytesRead, &isClosed, gGpiSearchConnectionName);
            if (result != 0) {
                if (result != GP_CONNECTION_FAILED) {
                    return result;
                }
                Gpi_SetError(connection, GP_ERROR_SEARCH_CONNECTION, gGpiSearchReadErrorMessage);
                Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_NON_FATAL);
                return GP_CONNECTION_FAILED;
            }
            if (strstr((u8 *)search->inputBuffer.buffer, (u8 *)gGpiSearchFinalTag) != 0) {
                offset = 0;
                operation->state = SEARCH_DONE;
                if (Gpi_HandleServerError(connection, search->inputBuffer.buffer, 1) != 0) {
                    search->remove = 1;
                    return GP_SERVER_ERROR;
                }
                if (search->type == SEARCH_PROFILES) {
                    isSearchDone = 0;
                    GpProfileSearchReply reply;
                    int more;

                    reply.result = GP_NO_ERROR;
                    reply.count = 0;
                    reply.more = GP_SEARCH_COMPLETE;
                    reply.matches = 0;
                    do {
                        READ_FIELD()
                        if (IS_TEXT(key, gGpiSearchResultsDoneKey)) {
                            READ_FIELD()
                            if (IS_TEXT(key, gGpiSearchReplyMoreKey)) {
                                if (!IS_TEXT(value, gGpiSearchZeroText)) {
                                    reply.more = GP_SEARCH_MORE;
                                }
                            }
                            isSearchDone = 1;
                        } else if (IS_TEXT(key, gGpiSearchResultKey)) {
                            reply.count++;
                            reply.matches = (GpProfileMatch *)GsMem_ResizeBlock(
                                reply.matches, reply.count * sizeof(GpProfileMatch));
                            if (reply.matches == 0) {
                                RETURN_OUT_OF_MEMORY
                            }
                            match = &reply.matches[reply.count - 1];
                            memset(match, 0, sizeof(GpProfileMatch));
                            match->profileId = atol(value);
                            isMatchDone = 0;
                            do {
                                int previous = offset;

                                READ_FIELD()
                                if (IS_TEXT(key, gGpiSearchNickReplyKey)) {
                                    Gpi_CopyString(match->nick, value, GP_NICK_SIZE);
                                } else if (IS_TEXT(key, gGpiSearchUniqueNickReplyKey)) {
                                    Gpi_CopyString(match->uniqueNick, value, GP_UNIQUE_NICK_SIZE);
                                } else if (IS_TEXT(key, gGpiFirstNameField)) {
                                    Gpi_CopyString(match->firstName, value, GP_FIRST_NAME_SIZE);
                                } else if (IS_TEXT(key, gGpiSearchLastNameReplyKey)) {
                                    Gpi_CopyString(match->lastName, value, GP_LAST_NAME_SIZE);
                                } else if (IS_TEXT(key, gGpiSearchEmailField)) {
                                    Gpi_CopyString(match->email, value, GP_EMAIL_SIZE);
                                } else if (IS_TEXT(key, gGpiSearchResultKey) ||
                                           IS_TEXT(key, gGpiSearchResultsDoneKey)) {
                                    /* The next match or the end: read it again outside. */
                                    isMatchDone = 1;
                                    offset = previous;
                                }
                            } while (isMatchDone == 0);
                        } else {
                            RETURN_UNEXPECTED_DATA
                        }
                    } while (isSearchDone == 0);
                    more = reply.more;
                    onProfiles = operation->callback;
                    if (onProfiles.function != 0) {
                        onProfiles.function(connection, &reply, onProfiles.user);
                    }
                    /* Ask for the rest, unless the game has changed `more`. */
                    if (more == GP_SEARCH_MORE && reply.more == GP_SEARCH_MORE) {
                        result = Gpi_StartProfileSearch(
                            connection, search->nick, search->uniqueNick, search->email,
                            search->firstName, search->lastName, search->icquin,
                            reply.count + search->skip, operation->wait,
                            operation->callback.function, operation->callback.user);
                        if (result != 0) {
                            return result;
                        }
                    }
                    GsMem_Free(reply.matches);
                    reply.matches = 0;
                } else if (search->type == SEARCH_EMAIL_VALID) {
                    onEmailValid = operation->callback;
                    if (onEmailValid.function != 0) {
                        READ_FIELD()
                        if (!IS_TEXT(key, gGpiEmailValidReplyKey)) {
                            RETURN_UNEXPECTED_DATA
                        }
                        EmailValidReply *reply =
                            (EmailValidReply *)GsMem_Alloc(sizeof(EmailValidReply));
                        if (reply == 0) {
                            RETURN_OUT_OF_MEMORY
                        }
                        reply->result = GP_NO_ERROR;
                        Gpi_CopyString(reply->email, search->email, GP_EMAIL_SIZE);
                        if (value[0] == '0') {
                            reply->isValid = 0;
                        } else {
                            reply->isValid = 1;
                        }
                        QUEUE_REPLY(onEmailValid, reply, CALLBACK_PLAIN)
                    }
                } else if (search->type == SEARCH_NICKS) {
                    onNicks = operation->callback;
                    if (onNicks.function != 0) {
                        NicksReply *reply = (NicksReply *)GsMem_Alloc(sizeof(NicksReply));
                        int isDone;

                        if (reply == 0) {
                            RETURN_OUT_OF_MEMORY
                        }
                        reply->result = GP_NO_ERROR;
                        strcpy(reply->email, search->email);
                        reply->count = 0;
                        reply->nicks = 0;
                        reply->uniqueNicks = 0;
                        READ_FIELD()
                        if (!IS_TEXT(key, gGpiSearchNrKey)) {
                            RETURN_UNEXPECTED_DATA
                        }
                        isDone = 0;
                        do {
                            READ_FIELD()
                            if (IS_TEXT(key, gGpiSearchNickReplyKey)) {
                                char **nicks = (char **)GsMem_ResizeBlock(
                                    reply->nicks, (reply->count + 1) * sizeof(char *));
                                char *nick;

                                if (nicks == 0) {
                                    RETURN_OUT_OF_MEMORY
                                }
                                reply->nicks = nicks;
                                nick = (char *)GsMem_Alloc(GP_NICK_SIZE);
                                if (nick == 0) {
                                    RETURN_OUT_OF_MEMORY
                                }
                                reply->nicks[reply->count] = nick;
                                Gpi_CopyString(reply->nicks[reply->count], value, GP_NICK_SIZE);
                                reply->count++;
                            } else if (IS_TEXT(key, gGpiSearchUniqueNickReplyKey)) {
                                /* Belongs to the nick before it. */
                                if (reply->count > 0) {
                                    char **uniqueNicks = (char **)GsMem_ResizeBlock(
                                        reply->uniqueNicks, reply->count * sizeof(char *));
                                    char *uniqueNick;

                                    if (uniqueNicks == 0) {
                                        RETURN_OUT_OF_MEMORY
                                    }
                                    reply->uniqueNicks = uniqueNicks;
                                    uniqueNick = (char *)GsMem_Alloc(GP_UNIQUE_NICK_SIZE);
                                    if (uniqueNick == 0) {
                                        RETURN_OUT_OF_MEMORY
                                    }
                                    reply->uniqueNicks[reply->count - 1] = uniqueNick;
                                    Gpi_CopyString(reply->uniqueNicks[reply->count - 1], value,
                                                   GP_UNIQUE_NICK_SIZE);
                                }
                            } else if (IS_TEXT(key, gGpiNicksDoneKey)) {
                                isDone = 1;
                            } else {
                                RETURN_UNEXPECTED_DATA
                            }
                        } while (isDone == 0);
                        QUEUE_REPLY(onNicks, reply, CALLBACK_NICKS)
                    }
                } else if (search->type == SEARCH_PRODUCT_PLAYERS) {
                    onPlayers = operation->callback;
                    if (onPlayers.function != 0) {
                        playersReply =
                            (ProductPlayersReply *)GsMem_Alloc(sizeof(ProductPlayersReply));
                        if (playersReply == 0) {
                            RETURN_OUT_OF_MEMORY
                        }
                        isPlayersDone = 0;
                        playersReply->productId = search->productId;
                        playersReply->result = GP_NO_ERROR;
                        playersReply->count = 0;
                        playersReply->players = 0;
                        do {
                            READ_FIELD()
                            if (IS_TEXT(key, gGpiPlayerSearchDoneKey)) {
                                isPlayersDone = 1;
                            } else if (IS_TEXT(key, gGpiSearchPlayerKey)) {
                                ProductPlayer *player;
                                int isPlayerDone;

                                playersReply->count++;
                                playersReply->players = (ProductPlayer *)GsMem_ResizeBlock(
                                    playersReply->players,
                                    playersReply->count * sizeof(ProductPlayer));
                                if (playersReply->players == 0) {
                                    RETURN_OUT_OF_MEMORY
                                }
                                player = &playersReply->players[playersReply->count - 1];
                                memset(player, 0, sizeof(ProductPlayer));
                                player->statusCode = 1;
                                player->profileId = atol(value);
                                isPlayerDone = 0;
                                do {
                                    int previous = offset;

                                    READ_FIELD()
                                    if (IS_TEXT(key, gGpiSearchReplyStatusKey)) {
                                        Gpi_CopyString(player->status, value, GP_STATUS_SIZE);
                                    } else if (IS_TEXT(key, gGpiSearchNickReplyKey)) {
                                        Gpi_CopyString(player->nick, value, GP_NICK_SIZE);
                                    }
                                    if (IS_TEXT(key, gGpiSearchStatusCodeKey)) {
                                        player->statusCode = atol(value);
                                    } else if (IS_TEXT(key, gGpiSearchPlayerKey) ||
                                               IS_TEXT(key, gGpiPlayerSearchDoneKey)) {
                                        offset = previous;
                                        isPlayerDone = 1;
                                    }
                                } while (isPlayerDone == 0);
                            } else {
                                RETURN_UNEXPECTED_DATA
                            }
                        } while (isPlayersDone == 0);
                        QUEUE_REPLY(onPlayers, playersReply, CALLBACK_PRODUCT_PLAYERS)
                    }
                } else if (search->type == SEARCH_CHECK_USER) {
                    onCheckUser = operation->callback;
                    if (onCheckUser.function != 0) {
                        READ_FIELD()
                        if (!IS_TEXT(key, gGpiSearchCurReplyKey)) {
                            RETURN_UNEXPECTED_DATA
                        }
                        int error = atol(value);
                        int profileId;
                        UserReply *reply;

                        if (error != 0) {
                            c->errorCode = error;
                            profileId = 0;
                        } else {
                            if (Gpi_CopyCommandValue(search->inputBuffer.buffer, gGpiSearchPidKey,
                                                     value, sizeof(value)) == 0) {
                                RETURN_UNEXPECTED_DATA
                            }
                            profileId = atol(value);
                        }
                        reply = (UserReply *)GsMem_Alloc(sizeof(UserReply));
                        if (reply == 0) {
                            RETURN_OUT_OF_MEMORY
                        }
                        reply->result = error;
                        reply->profileId = profileId;
                        QUEUE_REPLY(onCheckUser, reply, CALLBACK_PLAIN)
                    }
                } else if (search->type == SEARCH_NEW_USER) {
                    onNewUser = operation->callback;
                    if (onNewUser.function != 0) {
                        READ_FIELD()
                        if (!IS_TEXT(key, gGpiSearchNewUserReplyKey)) {
                            RETURN_UNEXPECTED_DATA
                        }
                        int error = atol(value);
                        int profileId;
                        UserReply *reply;

                        if (error != 0) {
                            c->errorCode = error;
                        }
                        if (Gpi_CopyCommandValue(search->inputBuffer.buffer, gGpiSearchPidKey, value,
                                                 sizeof(value)) == 0) {
                            if (error == 0) {
                                RETURN_UNEXPECTED_DATA
                            }
                            profileId = 0;
                        } else {
                            profileId = atol(value);
                        }
                        reply = (UserReply *)GsMem_Alloc(sizeof(UserReply));
                        if (reply == 0) {
                            RETURN_OUT_OF_MEMORY
                        }
                        reply->result = error;
                        reply->profileId = profileId;
                        QUEUE_REPLY(onNewUser, reply, CALLBACK_PLAIN)
                    }
                } else if (search->type == SEARCH_OTHERS) {
                    onOthers = operation->callback;
                    if (onOthers.function != 0) {
                        othersReply = (OthersReply *)GsMem_Alloc(sizeof(OthersReply));
                        if (othersReply == 0) {
                            RETURN_OUT_OF_MEMORY
                        }
                        othersReply->result = GP_NO_ERROR;
                        othersReply->count = 0;
                        othersReply->profiles = 0;
                        READ_FIELD()
                        if (!IS_TEXT(key, gGpiOthersReplyKey)) {
                            RETURN_UNEXPECTED_DATA
                        }
                        isOthersDone = 0;
                        do {
                            READ_FIELD()
                            if (IS_TEXT(key, gGpiSearchOthersDoneKey)) {
                                isOthersDone = 1;
                            } else if (IS_TEXT(key, gGpiSearchOtherKey)) {
                                GpProfileMatch *other;
                                GpProfileMatch *profiles = (GpProfileMatch *)GsMem_ResizeBlock(
                                    othersReply->profiles,
                                    (othersReply->count + 1) * sizeof(GpProfileMatch));

                                if (profiles == 0) {
                                    RETURN_OUT_OF_MEMORY
                                }
                                othersReply->profiles = profiles;
                                other = &othersReply->profiles[othersReply->count];
                                memset(other, 0, sizeof(GpProfileMatch));
                                othersReply->count++;
                                other->profileId = atol(value);
                                {
                                    int isOtherDone = 0;

                                    do {
                                        int previous = offset;

                                        READ_FIELD()
                                        if (IS_TEXT(key, gGpiSearchNickReplyKey)) {
                                            Gpi_CopyString(other->nick, value, GP_NICK_SIZE);
                                        } else if (IS_TEXT(key, gGpiSearchUniqueNickReplyKey)) {
                                            Gpi_CopyString(other->uniqueNick, value,
                                                           GP_UNIQUE_NICK_SIZE);
                                        } else if (IS_TEXT(key, gGpiSearchReplyFirstNameKey)) {
                                            Gpi_CopyString(other->firstName, value,
                                                           GP_FIRST_NAME_SIZE);
                                        } else if (IS_TEXT(key, gGpiLastNameField)) {
                                            Gpi_CopyString(other->lastName, value,
                                                           GP_LAST_NAME_SIZE);
                                        } else if (IS_TEXT(key, gGpiSearchEmailField)) {
                                            Gpi_CopyString(other->email, value, GP_EMAIL_SIZE);
                                        } else if (IS_TEXT(key, gGpiSearchOtherKey) ||
                                                   IS_TEXT(key, gGpiSearchOthersDoneKey)) {
                                            isOtherDone = 1;
                                            offset = previous;
                                        }
                                    } while (isOtherDone == 0);
                                }
                            } else {
                                RETURN_UNEXPECTED_DATA
                            }
                        } while (isOthersDone == 0);
                        QUEUE_REPLY(onOthers, othersReply, CALLBACK_OTHERS)
                    }
                } else if (search->type == SEARCH_UNIQUE_NICKS) {
                    onUniqueNicks = operation->callback;
                    if (onUniqueNicks.function != 0) {
                        int count = 0;
                        UniqueNicksReply *reply =
                            (UniqueNicksReply *)GsMem_Alloc(sizeof(UniqueNicksReply));
                        int isDone;

                        if (reply == 0) {
                            RETURN_OUT_OF_MEMORY
                        }
                        reply->result = GP_NO_ERROR;
                        reply->numSuggestedNicks = 0;
                        reply->suggestedNicks = 0;
                        READ_FIELD()
                        if (!IS_TEXT(key, gGpiSuggestedNicksReplyKey)) {
                            RETURN_UNEXPECTED_DATA
                        }
                        reply->numSuggestedNicks = atol(value);
                        reply->suggestedNicks =
                            (char **)GsMem_Alloc(reply->numSuggestedNicks * sizeof(char *));
                        if (reply->suggestedNicks == 0) {
                            RETURN_OUT_OF_MEMORY
                        }
                        isDone = 0;
                        do {
                            READ_FIELD()
                            if (IS_TEXT(key, gGpiSearchNickReplyKey)) {
                                reply->suggestedNicks[count] =
                                    (char *)GsMem_Alloc(GP_UNIQUE_NICK_SIZE);
                                if (reply->suggestedNicks[count] == 0) {
                                    RETURN_OUT_OF_MEMORY
                                }
                                Gpi_CopyString(reply->suggestedNicks[count], value,
                                               GP_UNIQUE_NICK_SIZE);
                                count++;
                            } else if (IS_TEXT(key, gGpiSearchSuggestionsDoneKey)) {
                                if (count != reply->numSuggestedNicks) {
                                    Assert_Fail(gGpiNickCountAssertText, gGpiSearchFileName, 0, 0x515);
                                }
                                reply->numSuggestedNicks = count;
                                isDone = 1;
                            } else {
                                RETURN_UNEXPECTED_DATA
                            }
                        } while (isDone == 0);
                        QUEUE_REPLY(onUniqueNicks, reply, CALLBACK_UNIQUE_NICKS)
                    }
                } else {
                    Assert_Fail(gGpiSearchZeroText, gGpiSearchFileName, 0, 0x52a);
                }
                search->remove = 1;
                again = 0;
            }
        }
        if (again != 0) {
            Gs_Sleep(10);
        }
    } while (again != 0);
    return GP_NO_ERROR;
}
