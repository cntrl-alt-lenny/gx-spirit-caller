#include "../game/ov003_core.h"

int Ov003_UpdateJanken(void) {
    int isOver = Ov003_RunJanken(&gOv003_Janken);

    Ov003_AddSprites(&gOv003_Janken);
    SpriteList_Send(ENGINE_MAIN);
    SpriteList_Send(ENGINE_SUB);
    SpriteList_Clear(ENGINE_MAIN);
    SpriteList_Clear(ENGINE_SUB);
    return isOver;
}
