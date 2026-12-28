#include "../game/sprite_list.h"

void SpriteList_HideAll(int engine) {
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
    MIi_CpuClearFast(OAM_HIDDEN, queue, sizeof(queue->output));
}
