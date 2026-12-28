#include "../game/ov013_core.h"

/* Frees everything at the end of the scene. */
void Ov013_FreeAcademy(void) {
    VBlank_ClearCallback();
    Ov000_FreeBlockList();
    Ov013_FreeOptionalWorkBlock();
    Ov000_SetCursorSounds(0);
    GameText_Free();
    SpriteList_Free(ENGINE_MAIN);
    SpriteList_Free(ENGINE_SUB);
}
