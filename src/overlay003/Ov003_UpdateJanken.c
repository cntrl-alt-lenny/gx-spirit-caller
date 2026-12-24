#include "game/ov003_core.h"

int Ov003_UpdateJanken(void) {
    int isOver = Ov003_RunJanken(&gOv003_Janken);

    Ov003_AddSprites(&gOv003_Janken);
    func_02005e20(ENGINE_MAIN);
    func_02005e20(ENGINE_SUB);
    func_02005ca0(ENGINE_MAIN);
    func_02005ca0(ENGINE_SUB);
    return isOver;
}
