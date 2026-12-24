#include "../game/ov016_core.h"

/* Does what a key or a button stands for; returns 1 when the scene has to end. */
int Ov016_DoMenuAction(FriendMenu *menu, int action) {
    u32 planes;

    switch (action) {
    case MENU_BACK:
        PLAY_SOUND(SOUND_RETURN);
        return 1;
    case MENU_CODE_INPUT:
        menu->page = PAGE_CODE_INPUT;
        PLAY_SOUND(SOUND_DECIDE);
        planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~PLANE_OBJ);
        Ov016_ClearPage(menu);
        planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~PLANE_BG2);
        Ov016_OpenCodeInput(&gOv016_CodeInput);
        break;
    case MENU_ROSTER:
        if (gOv016_SceneState.friends[0].isUsed != 0) {
            planes = (REG_DISPCNT & PLANES_MASK) >> 8;
            REG_DISPCNT =
                (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~(PLANE_BG1 | PLANE_BG2));
            menu->page = PAGE_ROSTER;
            planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~PLANE_OBJ);
            Ov016_ClearPage(menu);
            planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~PLANE_BG2);
            Ov016_OpenRoster(&gOv016_Roster);
            PLAY_SOUND(SOUND_DECIDE);
        } else {
            Ov016_OpenDialog(&gOv016_Dialog, DIALOG_OK, func_0202c06c(TEXT_NO_FRIENDS));
            PLAY_SOUND(SOUND_UNABLE);
        }
        break;
    }
    return 0;
}
