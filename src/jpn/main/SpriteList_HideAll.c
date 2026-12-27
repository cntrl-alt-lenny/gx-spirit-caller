#include "../game/sprite_list.h"

void SpriteList_HideAll(int engine) {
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
    MIi_CpuClearFast(OAM_HIDDEN, queue, sizeof(queue->output));
}
