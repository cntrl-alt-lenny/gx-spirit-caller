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
    func_02005c44(ENGINE_SUB);
    func_02005c44(ENGINE_MAIN);
    func_02001b84();
    if (gOv014_Menu.toKeyboard != 0) {
        func_ov005_021acf28(gOv014_FontMemory, FONT_MEMORY_SIZE);
        gOv014_Scene.step = STEP_KEYBOARD - 1;  /* Ov014_RunCharaMakeScene adds 1 */
    } else {
        func_0202c158();
        func_0202aeec();
        func_020068fc();
    }
    return 1;
}
