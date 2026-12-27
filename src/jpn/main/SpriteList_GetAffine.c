#include "../game/sprite_list.h"

Sprite *SpriteList_GetAffine(int engine, int index) {
    SpriteQueue *queue;

    switch (engine) {
    case ENGINE_MAIN:
        queue = data_02103c8c[0];
        break;
    case ENGINE_SUB:
        queue = data_02103c8c[1];
        break;
    default:
        queue = 0;
        break;
    }
    return &queue->output[index * 4];
}
