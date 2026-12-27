#include "../game/sprite_list.h"

void SpriteList_Free(int engine) {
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
    Task_InvokeLocked(queue);
}
