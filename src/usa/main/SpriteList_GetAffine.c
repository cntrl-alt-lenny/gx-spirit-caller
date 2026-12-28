#include "../game/sprite_list.h"

Sprite *SpriteList_GetAffine(int engine, int index) {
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
    return &queue->output[index * 4];
}
