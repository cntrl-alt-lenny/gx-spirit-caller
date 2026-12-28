#include "../game/sprite_list.h"

void SpriteList_Free(int engine) {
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
    Task_InvokeLocked(queue);
}
