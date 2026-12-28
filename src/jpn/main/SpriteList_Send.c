#include "../game/sprite_list.h"

#include <nitro/os_cache.h>

void SpriteList_Send(int engine) {
    SpriteQueue *queue;
    int order, count, index;

    switch (engine) {
    case ENGINE_MAIN:
        queue = gSpriteQueues[0];
        break;
    case ENGINE_SUB:
        queue = gSpriteQueues[1];
        break;
    default:
        queue = 0;
        break;
    }
    count = 0;
    for (order = 0; order < SPRITE_ORDERS; order++) {
        index = queue->first[order];
        while (index != SPRITE_END) {
            MIi_CpuCopy16(&queue->entries[index].sprite, &queue->output[count++], SPRITE_SIZE);
            index = queue->entries[index].next;
        }
    }
    DC_FlushRange(queue, sizeof(queue->output));
    queue->send(queue, 0, sizeof(queue->output));
}
