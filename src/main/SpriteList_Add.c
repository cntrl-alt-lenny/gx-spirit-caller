#include "game/sprite_list.h"

Sprite *SpriteList_Add(int engine, int order) {
    SpriteQueue *queue;

    switch (engine) {
    case ENGINE_MAIN:
        queue = data_02103d6c[0];
        break;
    case ENGINE_SUB:
        queue = data_02103d6c[1];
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
