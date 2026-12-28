#include "../game/ov014_core.h"

/* Sets the menu up. The first time it takes the saved name, if that is in the language of the
 * game; after the keyboard it keeps what is there. */
int Ov014_InitMenu(CharaMakeMenu *menu) {
    if (menu->toKeyboard == 0) {
        MIi_CpuClearFast(0, &gOv014_Menu, sizeof(gOv014_Menu));
        if (gSave.language == gSave.nameLanguage) {
            strcpy(menu->name, gSave.name);
        } else {
            MIi_CpuClearFast(0, menu->name, sizeof(menu->name));
        }
    }
    menu->toKeyboard = 0;
    menu->timer = 0;
    menu->state = MENU_FADE_IN;
    menu->dialog = DIALOG_NONE;
    if (gOv014_Scene.nameFirst != 0) {
        menu->toKeyboard = 1;
        Ov005_SetKeyboardText(menu->name, KEYBOARD_FIRST_NAME);
    } else {
        Ov014_InitLowerScreen(menu);
    }
    return 1;
}
