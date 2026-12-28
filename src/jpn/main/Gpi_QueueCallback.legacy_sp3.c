#include "../game/buddy_service.h"

extern char gGpiCallbackOutOfMemoryText[];

/* Puts an answer at the end of the queue. `operation` may be null. */
int Gpi_QueueCallback(GpConnection **connection, GpCallback callback, void *reply,
                      GpOperation *operation, int kind) {
    GpConnection *c = *connection;
    GpQueuedCallback *item = GsMem_Alloc(sizeof(GpQueuedCallback));

    if (item == 0) {
        Gpi_SetErrorString(connection, gGpiCallbackOutOfMemoryText);
        return GP_OUT_OF_MEMORY;
    }
    item->callback = callback;
    item->reply = reply;
    if (operation != 0) {
        item->operationId = operation->id;
    } else {
        item->operationId = 0;
    }
    item->kind = kind;
    item->next = 0;
    if (c->firstCallback == 0) {
        c->firstCallback = item;
    }
    if (c->lastCallback != 0) {
        c->lastCallback->next = item;
    }
    c->lastCallback = item;
    return GP_NO_ERROR;
}
