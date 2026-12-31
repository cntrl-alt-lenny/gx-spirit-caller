#include "../game/server_browser.h"

/* Puts the server first in the queue. */
void GsQuery_PrependServer(GsServerQueue *queue, GsServer *server) {
    server->next = queue->head;
    queue->head = server;
    if (queue->tail == 0) {
        queue->tail = server;
    }
    queue->count++;
}
