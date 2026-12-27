#include "../game/sprite_list.h"

void SpriteList_Create(int engines) {
    if (engines & ENGINE_MAIN) {
        data_02103c8c[0] = Task_PostLocked(sizeof(SpriteQueue), 4, 1);
        SpriteList_Init(ENGINE_MAIN);
    }
    if (engines & ENGINE_SUB) {
        data_02103c8c[1] = Task_PostLocked(sizeof(SpriteQueue), 4, 1);
        SpriteList_Init(ENGINE_SUB);
    }
}
