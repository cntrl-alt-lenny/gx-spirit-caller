/* The volatile access preserves a second read of the queue. */
#include <nitro/os_sync.h>
#include "../game/message_queues.h"

void OS_InitMessageQueue(void *storage, void *messages, int capacity) {
    volatile OSMessageQueue *queue = storage;

    queue->sendQueue.tail = 0;
    queue->sendQueue.head = queue->sendQueue.tail;
    queue->recvQueue.tail = 0;
    queue->recvQueue.head = queue->recvQueue.tail;
    queue->slots = messages;
    queue->capacity = capacity;
    queue->first = 0;
    queue->used = 0;
}
