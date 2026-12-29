#include "../game/ov005_widgets.h"
#include "../game/ov005_local.h"

/* Second step. */
int Ov005_UpdateKeyboard(void) {
    int isFinished = Ov005_RunKeyboard(&gOv005_Keyboard);

    Ov005_AddKeyboardSprites(&gOv005_Keyboard);
    SpriteList_Send(ENGINE_MAIN);
    SpriteList_Send(ENGINE_SUB);
    SpriteList_Clear(ENGINE_MAIN);
    SpriteList_Clear(ENGINE_SUB);
    return isFinished;
}
