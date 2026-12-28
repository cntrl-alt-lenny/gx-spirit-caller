#include "../game/sprite_list.h"

/* Puts a sprite at the head of the list of its order. */
void SpriteList_LinkEntry(int index, int order, int engine) {
    SpriteQueue *queue;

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
    queue->entries[index].next = queue->first[order];
    queue->first[order] = index;
}
