#include "../game/ov014_core.h"

/* Third step: frees the sprites and the fonts, and saves the character. If the player wants to
 * change the name, the keyboard comes next; otherwise the scene is over. */
int Ov014_FinishCharaMake(void) {
    REG_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    if (gOv014_Scene.nameFirst == 0) {
        Ov014_FinishMenu(&gOv014_Menu);
        Ov014_FreePlayerSprites(&gOv014_Player);
    }
    SpriteList_Free(ENGINE_SUB);
    SpriteList_Free(ENGINE_MAIN);
    Text_FreeFonts();
    if (gOv014_Menu.toKeyboard != 0) {
        Ov005_SetKeyboardFontMemory(gOv014_FontMemory, FONT_MEMORY_SIZE);
        gOv014_Scene.step = STEP_KEYBOARD - 1;  /* Ov014_RunCharaMakeScene adds 1 */
    } else {
        GameText_Free();
        CardData_Free();
        Memory_FreeGroups();
    }
    return 1;
}
