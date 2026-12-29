/* The volatile access forces a reload of the cleared tail when setting the head. */

#include "../game/server_browser.h"

void GsQuery_InitQueue(GsServerQueue *p) {
    GsServer *volatile *tail = &p->tail;

    *tail = 0;
    p->head = *tail;
    p->count = 0;
}
