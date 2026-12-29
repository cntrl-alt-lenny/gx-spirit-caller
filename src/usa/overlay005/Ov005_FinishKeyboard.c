#include "../game/ov005_widgets.h"
#include "../game/ov005_local.h"

/* Last step. */
int Ov005_FinishKeyboard(void) {
    gOv005_KeyboardState.isTextEntered = Ov005_CloseKeyboard(&gOv005_Keyboard);
    SpriteList_Free(ENGINE_MAIN);
    SpriteList_Free(ENGINE_SUB);
    Text_FreeFonts();
    return 1;
}
