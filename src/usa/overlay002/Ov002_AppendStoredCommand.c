#include "../game/ov002_command.h"

/* Volatile keeps the separate reads of the queue length after the first store. */
void Ov002_AppendStoredCommand(u16 command, u16 a, u16 b, u16 c) {
    volatile Ov002CommandQueue *queue = &COMMAND_QUEUE;
    u32 index = queue->count;

    if (index >= DUEL_QUEUE_CAPACITY) {
        return;
    }
    COMMAND_QUEUE.entries[index].p = command;
    COMMAND_QUEUE.entries[queue->count].a = a;
    COMMAND_QUEUE.entries[queue->count].b = b;
    COMMAND_QUEUE.entries[queue->count].c = c;
    queue->count = queue->count + 1;
}
