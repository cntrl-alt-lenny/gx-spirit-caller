#include <runtime/stdio.h>
#include <runtime/string.h>
#include <runtime/string_compare.h>
#include "../game/buddy_service.h"
#include "game/types.h"

/* The answers for the callbacks. All begin with the sender. */
typedef struct {
    int profileId;
    int date;
    char *text;
} TextReply;

typedef struct {
    int profileId;
    int date;
    int index;              /* for Gp_GetBuddyStatus */
} StatusReply;

typedef struct {
    int profileId;
    int date;
    char reason[0x404];     /* GP_REASON_SIZE and the padding */
} RequestReply;

typedef struct {
    int profileId;
    int number;             /* |p| */
    char text[0x100];       /* |l| */
} Reply101;

extern char gGpiBuddyMessageKey[];    /* \bm\ */
extern char gGpiMessageKey[];    /* \msg\ */
extern char gGpiBuddyUnexpectedDataError[];
extern char gGpiBuddyMessageFromKey[];    /* \f\ */
extern char gGpiDateKey[];    /* \date\ */
extern char gGpiBuddyOutOfMemoryText[];
extern char gGpiSignedMarker[];    /* |signed| */
extern char gGpiStatusCodeTag[];    /* |s| */
extern char gGpiStatusStringKey[];    /* |ss| */
extern char gGpiLocationStringKey[];    /* |ls| */
extern char gGpiIpKey[];    /* |ip| */
extern char gGpiBuddyPTag[];    /* |p| */
extern char gGpiMessage101TextTag[];    /* |l| */
extern char gGpiPongMessageText[];    /* 1 */

#define RETURN_UNEXPECTED_DATA { \
    Gpi_SetError(connection, GP_ERROR_UNEXPECTED_DATA, gGpiBuddyUnexpectedDataError); \
    Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL); \
    return GP_CONNECTION_FAILED; \
}
#define RETURN_OUT_OF_MEMORY { \
    Gpi_SetErrorString(connection, gGpiBuddyOutOfMemoryText); \
    return GP_OUT_OF_MEMORY; \
}
#define FIND(text, part) ((char *)strstr((u8 *)(text), (const u8 *)(part)))

/* Handles a message that another player, or the server for one, has sent (\bm\type\f\sender). The
 * game is only told if it has set the callback for the type. */
int Gpi_HandleBuddyMessage(GpConnection **connection, char *line) {
    int type, profileId, date, result;
    GpBuddy *buddy;
    GpConnection *c = *connection;
    GpProfile *profile;

    GpCallback onText, on101, onStatus, onRequest;
    char number[16];
    char message[0x1000];
    char text[GP_STATUS_SIZE];

    if (!Gpi_CopyCommandValue(line, gGpiBuddyMessageKey, message, sizeof(message))) {
        RETURN_UNEXPECTED_DATA
    }
    type = atol(message);
    if (!Gpi_CopyCommandValue(line, gGpiBuddyMessageFromKey, message, sizeof(message))) {
        RETURN_UNEXPECTED_DATA
    }
    profileId = atol(message);
    if (Gpi_CopyCommandValue(line, gGpiDateKey, message, sizeof(message))) {
        date = atol(message);
    } else {
        date = Gs_GetSeconds(0);
    }
    switch (type) {
    case BUDDY_MESSAGE_TEXT: {
        TextReply *reply;

        onText = c->callbacks[GP_CALLBACK_BUDDY_MESSAGE];
        if (!onText.function) {
            break;
        }
        reply = (TextReply *)GsMem_Alloc(sizeof(TextReply));
        if (!reply) {
            RETURN_OUT_OF_MEMORY
        }
        if (!Gpi_CopyCommandValue(line, gGpiMessageKey, message, sizeof(message))) {
            RETURN_UNEXPECTED_DATA
        }
        reply->text = GsMem_Alloc(Runtime_GetStringLength(message) + 1);
        if (!reply->text) {
            RETURN_OUT_OF_MEMORY
        }
        strcpy(reply->text, message);
        reply->profileId = profileId;
        reply->date = date;
        result = Gpi_QueueCallback(connection, onText, reply, 0, CALLBACK_BUDDY_MESSAGE);
        if (result) {
            return result;
        }
        break;
    }
    case BUDDY_MESSAGE_REQUEST: {
        profile = Gpi_GetOrCreateProfile(connection, profileId);
        char *signature;
        RequestReply *reply;

        if (!profile) {
            RETURN_OUT_OF_MEMORY
        }
        if (!Gpi_CopyCommandValue(line, gGpiMessageKey, message, sizeof(message))) {
            RETURN_UNEXPECTED_DATA
        }
        /* The reason ends where |signed| begins; 32 characters follow it. */
        signature = FIND(message, gGpiSignedMarker);
        if (!signature) {
            RETURN_UNEXPECTED_DATA
        }
        *signature = 0;
        if (Runtime_GetStringLength(signature + 8) != 32) {
            RETURN_UNEXPECTED_DATA
        }
        GsMem_Free(profile->authSignature);
        profile->authSignature = 0;
        profile->authSignature = Gs_DuplicateString(signature + 8);
        profile->requestCount++;
        onRequest = c->callbacks[GP_CALLBACK_BUDDY_REQUEST];
        if (!onRequest.function) {
            break;
        }
        reply = (RequestReply *)GsMem_Alloc(sizeof(RequestReply));
        if (!reply) {
            RETURN_OUT_OF_MEMORY
        }
        Gpi_CopyString(reply->reason, message, GP_REASON_SIZE);
        reply->profileId = profileId;
        reply->date = date;
        result = Gpi_QueueCallback(connection, onRequest, reply, 0, CALLBACK_BUDDY_REQUEST);
        if (result) {
            return result;
        }
        break;
    }
    case BUDDY_MESSAGE_STATUS: {
        profile = Gpi_GetOrCreateProfile(connection, profileId);
        StatusReply *reply;

        if (!profile) {
            RETURN_OUT_OF_MEMORY
        }
        if (!profile->buddy) {
            profile->buddy = GsMem_Alloc(sizeof(GpBuddy));
            if (!profile->buddy) {
                RETURN_OUT_OF_MEMORY
            }
            __builtin__clear((unsigned char *)profile->buddy, sizeof(GpBuddy));
            profile->buddy->index = c->profileList.numBuddies++;
        }
        buddy = profile->buddy;
        if (!Gpi_CopyCommandValue(line, gGpiMessageKey, message, sizeof(message))) {
            RETURN_UNEXPECTED_DATA
        }
        if (!Gpi_CopyCommandValue(message, gGpiStatusCodeTag, number, sizeof(number))) {
            RETURN_UNEXPECTED_DATA
        }
        buddy->status = atol(number);
        GsMem_Free(buddy->statusString);
        buddy->statusString = 0;
        if (!Gpi_CopyCommandValue(message, gGpiStatusStringKey, text, sizeof(text))) {
            text[0] = 0;
        }
        buddy->statusString = Gs_DuplicateString(text);
        if (!buddy->statusString) {
            RETURN_OUT_OF_MEMORY
        }
        GsMem_Free(buddy->locationString);
        buddy->locationString = 0;
        if (!Gpi_CopyCommandValue(message, gGpiLocationStringKey, text, sizeof(text))) {
            text[0] = 0;
        }
        buddy->locationString = Gs_DuplicateString(text);
        if (!buddy->locationString) {
            RETURN_OUT_OF_MEMORY
        }
        if (!Gpi_CopyCommandValue(message, gGpiIpKey, number, sizeof(number))) {
            buddy->address = 0;
        } else {
            /* Reverses the byte order; the original reads the number again for each byte. */
            unsigned int a, b, d, e;

            a = atol(number);
            b = atol(number);
            d = atol(number);
            e = atol(number);
            buddy->address = ((((d >> 24) & 0xff) | ((e >> 8) & 0xff00)) | ((b << 8) & 0xff0000)) |
                             ((a << 24) & 0xff000000);
        }
        if (!Gpi_CopyCommandValue(message, gGpiBuddyPTag, number, sizeof(number))) {
            buddy->port = 0;
        } else {
            unsigned short port = atol(number);

            buddy->port = (unsigned short)(((port >> 8) & 0xff) | ((port << 8) & 0xff00));
        }
        onStatus = c->callbacks[GP_CALLBACK_BUDDY_STATUS];
        if (!onStatus.function) {
            break;
        }
        reply = (StatusReply *)GsMem_Alloc(sizeof(StatusReply));
        if (!reply) {
            RETURN_OUT_OF_MEMORY
        }
        reply->profileId = profileId;
        reply->index = buddy->index;
        reply->date = date;
        result = Gpi_QueueCallback(connection, onStatus, reply, 0, CALLBACK_BUDDY_STATUS);
        if (result) {
            return result;
        }
        break;
    }
    case BUDDY_MESSAGE_101: {
        char *p;
        int value;
        Reply101 *reply;

        if (!Gpi_CopyCommandValue(line, gGpiMessageKey, message, sizeof(message))) {
            RETURN_UNEXPECTED_DATA
        }
        p = FIND(message, gGpiBuddyPTag);
        if (!p) {
            RETURN_UNEXPECTED_DATA
        }
        if (!p[3]) {
            RETURN_UNEXPECTED_DATA
        }
        value = atol(p + 3);
        p = FIND(message, gGpiMessage101TextTag);
        if (!p) {
            text[0] = 0;
        } else {
            Gpi_CopyString(text, p + 3, sizeof(text));
        }
        on101 = c->callbacks[GP_CALLBACK_4];
        if (!on101.function) {
            break;
        }
        reply = (Reply101 *)GsMem_Alloc(sizeof(Reply101));
        if (!reply) {
            RETURN_OUT_OF_MEMORY
        }
        reply->profileId = profileId;
        reply->number = value;
        strcpy(reply->text, text);
        result = Gpi_QueueCallback(connection, on101, reply, 0, CALLBACK_PLAIN);
        if (result) {
            return result;
        }
        break;
    }
    case BUDDY_MESSAGE_PING:
        if (!Gpi_CopyCommandValue(line, gGpiMessageKey, message, sizeof(message))) {
            RETURN_UNEXPECTED_DATA
        }
        Gpi_RouteBuddyMessage(connection, profileId, BUDDY_MESSAGE_PONG, gGpiPongMessageText);
        break;
    }
    return GP_NO_ERROR;
}
