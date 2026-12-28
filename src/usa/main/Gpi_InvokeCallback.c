#include "../game/buddy_service.h"

extern char gGpiCallbackNotNullAssert[], gGpiCallbackFileName[], gGpiCallbackArgAssertText[];
/* The answers, as far as their blocks are freed here. */
typedef struct { int x0; int count; void *items; void *xc; void *x10; } Data;
typedef struct { char pad[0x38]; int count; void **a; void **b; } Arrays;

void Gpi_InvokeCallback(GpConnection **connection, GpQueuedCallback *item) {
    if (item->callback.function == 0) Assert_Fail(gGpiCallbackNotNullAssert, gGpiCallbackFileName, 0, 0x6e);
    if (item->reply == 0) Assert_Fail(gGpiCallbackArgAssertText, gGpiCallbackFileName, 0, 0x6f);
    item->callback.function(connection, item->reply, item->callback.user);
    if (item->kind == CALLBACK_BUDDY_MESSAGE) {
        GsMem_Free(((Data *)item->reply)->items);
        ((Data *)item->reply)->items = 0;
    } else if (item->kind == CALLBACK_NICKS) {
        Arrays *p = item->reply;
        int i;
        for (i = 0; i < p->count; i++) {
            GsMem_Free(p->a[i]);
            p->a[i] = 0;
            GsMem_Free(p->b[i]);
            p->b[i] = 0;
        }
        GsMem_Free(p->a);
        p->a = 0;
        GsMem_Free(p->b);
        p->b = 0;
    } else if (item->kind == CALLBACK_PRODUCT_PLAYERS) {
        Data *p = item->reply;
        GsMem_Free(p->xc);
        p->xc = 0;
    } else if (item->kind == 7) {
        Data *p = item->reply;
        if (p->x10 != 0) { GsMem_Free(p->x10); p->x10 = 0; }
    } else if (item->kind == CALLBACK_OTHERS) {
        Data *p = item->reply;
        if (p->items != 0) { GsMem_Free(p->items); p->items = 0; }
    } else if (item->kind == CALLBACK_UNIQUE_NICKS) {
        Data *p = item->reply;
        int i;
        for (i = 0; i < p->count; i++) {
            GsMem_Free(((void **)p->items)[i]);
            ((void **)p->items)[i] = 0;
        }
        GsMem_Free(p->items);
        p->items = 0;
    }
    GsMem_Free(item->reply);
    item->reply = 0;
    GsMem_Free(item);
}
