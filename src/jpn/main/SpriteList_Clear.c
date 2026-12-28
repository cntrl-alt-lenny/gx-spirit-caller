#include "../game/sprite_list.h"

void SpriteList_Clear(int engine) {
    int order;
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
    for (order = 0; order < SPRITE_ORDERS; order++) {
        queue->first[order] = SPRITE_END;
    }
    queue->count = 0;
    SpriteList_HideAll(engine);
}
