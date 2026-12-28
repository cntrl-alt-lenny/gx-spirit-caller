#include "../game/sprite_list.h"

Sprite *SpriteList_Add(int engine, int order) {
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
    if (queue->count < SPRITES_PER_ENGINE) {
        SpriteList_LinkEntry(queue->count, order, engine);
        return &queue->entries[queue->count++].sprite;
    }
    return 0;
}
