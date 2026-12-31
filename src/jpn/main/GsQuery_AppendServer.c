#include "../game/server_browser.h"

/* Puts the server last in the queue. */
void GsQuery_AppendServer(GsServerQueue *queue, GsServer *server) {
    GsServer *last = queue->tail;

    if (last) {
        last->next = server;
    }
    queue->tail = server;
    server->next = 0;
    if (queue->head == 0) {
        queue->head = server;
    }
    queue->count++;
}
