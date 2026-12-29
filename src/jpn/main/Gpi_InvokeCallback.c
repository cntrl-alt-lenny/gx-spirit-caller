#include "../game/buddy_service.h"

extern char gGpiCallbackNotNullAssert[], gGpiCallbackFileName[], gGpiCallbackArgAssertText[];

typedef struct {
    int profileId;
    int date;
    char *text;
} TextReply;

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
} ProductPlayer;

typedef struct {
    int result;
    int productId;
    int count;
    ProductPlayer *players;
} ProductPlayersReply;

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

typedef struct {
    char pad[0x10];
    void *unk10;
} Reply7;

void Gpi_InvokeCallback(GpConnection **connection, GpQueuedCallback *item) {
    if (item->callback.function == 0) {
        Assert_Fail(gGpiCallbackNotNullAssert, gGpiCallbackFileName, 0, 0x6e);
    }
    if (item->reply == 0) {
        Assert_Fail(gGpiCallbackArgAssertText, gGpiCallbackFileName, 0, 0x6f);
    }
    item->callback.function(connection, item->reply, item->callback.user);
    if (item->kind == CALLBACK_BUDDY_MESSAGE) {
        GsMem_Free(((TextReply *)item->reply)->text);
        ((TextReply *)item->reply)->text = 0;
    } else if (item->kind == CALLBACK_NICKS) {
        NicksReply *reply = item->reply;
        int i;
        for (i = 0; i < reply->count; i++) {
            GsMem_Free(reply->nicks[i]);
            reply->nicks[i] = 0;
            GsMem_Free(reply->uniqueNicks[i]);
            reply->uniqueNicks[i] = 0;
        }
        GsMem_Free(reply->nicks);
        reply->nicks = 0;
        GsMem_Free(reply->uniqueNicks);
        reply->uniqueNicks = 0;
    } else if (item->kind == CALLBACK_PRODUCT_PLAYERS) {
        ProductPlayersReply *reply = item->reply;
        GsMem_Free(reply->players);
        reply->players = 0;
    } else if (item->kind == 7) {
        Reply7 *reply = item->reply;
        if (reply->unk10 != 0) {
            GsMem_Free(reply->unk10);
            reply->unk10 = 0;
        }
    } else if (item->kind == CALLBACK_OTHERS) {
        OthersReply *reply = item->reply;
        if (reply->profiles != 0) {
            GsMem_Free(reply->profiles);
            reply->profiles = 0;
        }
    } else if (item->kind == CALLBACK_UNIQUE_NICKS) {
        UniqueNicksReply *reply = item->reply;
        int i;
        for (i = 0; i < reply->numSuggestedNicks; i++) {
            GsMem_Free(reply->suggestedNicks[i]);
            reply->suggestedNicks[i] = 0;
        }
        GsMem_Free(reply->suggestedNicks);
        reply->suggestedNicks = 0;
    }
    GsMem_Free(item->reply);
    item->reply = 0;
    GsMem_Free(item);
}
