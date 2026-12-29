#include "../game/buddy_service.h"

/* Calls the functions of the queued answers: all of them, or with an operation id only those of
 * that operation and the errors. */
int Gpi_DispatchCallbacks(GpConnection **connection, int operationId) {
    GpConnection *c = *connection;
    GpQueuedCallback *first;
    GpQueuedCallback *last;
    GpQueuedCallback *previous;
    GpQueuedCallback *item;
    GpQueuedCallback *next;

    if (operationId != 0) {
        first = c->firstCallback;
        last = c->lastCallback;
        previous = 0;
        c->firstCallback = 0;
        c->lastCallback = 0;
        item = first;
        while (item != 0) {
            next = item->next;
            if (item->operationId == operationId || item->kind == CALLBACK_ERROR) {
                if (previous != 0) {
                    previous->next = next;
                } else {
                    first = next;
                }
                if (last == item) {
                    last = previous;
                }
                Gpi_InvokeAndFreeQueuedCallback(connection, item);
            } else {
                previous = item;
            }
            item = next;
        }
        if (c->firstCallback != 0) {
            c->lastCallback->next = first;
            c->lastCallback = last;
        } else {
            c->firstCallback = first;
            c->lastCallback = last;
        }
        return 0;
    }
    while ((item = c->firstCallback) != 0) {
        c->firstCallback = 0;
        c->lastCallback = 0;
        while (item != 0) {
            next = item->next;
            Gpi_InvokeAndFreeQueuedCallback(connection, item);
            item = next;
        }
    }
    return 0;
}
