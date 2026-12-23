#include "../game/ov014_core.h"

/* Sets the menu up. The first time it takes the saved name, if that is in the language of the
 * game; after the keyboard it keeps what is there. */
int Ov014_InitMenu(CharaMakeMenu *menu) {
    if (menu->toKeyboard == 0) {
        MIi_CpuClearFast(0, &gOv014_Menu, sizeof(gOv014_Menu));
        if (data_02104e6c.language == data_02104e6c.nameLanguage) {
            strcpy(menu->name, data_02104e6c.name);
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
        func_ov005_021acf10(menu->name, KEYBOARD_FIRST_NAME);
    } else {
        func_ov014_021b2eb8(menu);
    }
    return 1;
}
