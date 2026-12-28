#include "../game/sprite_list.h"

void SpriteList_Create(int engines) {
    if (engines & ENGINE_MAIN) {
        gSpriteQueues[0] = Task_PostLocked(sizeof(SpriteQueue), 4, 1);
        SpriteList_Init(ENGINE_MAIN);
    }
    if (engines & ENGINE_SUB) {
        gSpriteQueues[1] = Task_PostLocked(sizeof(SpriteQueue), 4, 1);
        SpriteList_Init(ENGINE_SUB);
    }
}
