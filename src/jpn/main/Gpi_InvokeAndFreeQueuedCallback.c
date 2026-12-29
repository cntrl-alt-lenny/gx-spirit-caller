#include "../game/profile_text.h"
#include "../game/profile_replies.h"
#include "../game/buddy_service.h"

typedef struct {
    char pad[0x10];
    void *unk10;
} CallbackReply7;

void Gpi_InvokeAndFreeQueuedCallback(GpConnection **connection, GpQueuedCallback *item) {
    if (item->callback.function == 0) {
        Assert_Fail(gGpiCallbackNotNullAssert, gGpiCallbackFileName, 0, 0x6e);
    }
    if (item->reply == 0) {
        Assert_Fail(gGpiCallbackArgAssertText, gGpiCallbackFileName, 0, 0x6f);
    }
    item->callback.function(connection, item->reply, item->callback.user);
    if (item->kind == CALLBACK_BUDDY_MESSAGE) {
        GsMem_Free(((GpTextReply *)item->reply)->text);
        ((GpTextReply *)item->reply)->text = 0;
    } else if (item->kind == CALLBACK_NICKS) {
        GpNicksReply *reply = item->reply;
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
        GpProductPlayersReply *reply = item->reply;
        GsMem_Free(reply->players);
        reply->players = 0;
    } else if (item->kind == 7) {
        CallbackReply7 *reply = item->reply;
        if (reply->unk10 != 0) {
            GsMem_Free(reply->unk10);
            reply->unk10 = 0;
        }
    } else if (item->kind == CALLBACK_OTHERS) {
        GpOthersReply *reply = item->reply;
        if (reply->profiles != 0) {
            GsMem_Free(reply->profiles);
            reply->profiles = 0;
        }
    } else if (item->kind == CALLBACK_UNIQUE_NICKS) {
        GpUniqueNicksReply *reply = item->reply;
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
